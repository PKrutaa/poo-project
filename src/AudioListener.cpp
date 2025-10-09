#include "../design/AudioListener.h"
#include "../design/Exceptions.h"
#include "../design/RingBuffer.h"
#include <portaudio.h>
#include <iostream>
#include <cstring>

// Estrutura interna para gerenciar o stream do PortAudio
struct AudioStreamData {
    RingBuffer<float>* ringBuffer;
    std::function<void(const std::vector<float>&)> callback;
    bool hasCallback;
    int channels;
    void* paStream;  // PaStream* armazenado como void* para evitar incluir portaudio.h no header
};

// Callback estático do PortAudio
static int portAudioCallback(const void* inputBuffer, void* outputBuffer,
                            unsigned long framesPerBuffer,
                            const PaStreamCallbackTimeInfo* timeInfo,
                            PaStreamCallbackFlags statusFlags,
                            void* userData) {
    (void)outputBuffer;
    (void)timeInfo;
    (void)statusFlags;
    
    AudioStreamData* streamData = static_cast<AudioStreamData*>(userData);
    const float* in = static_cast<const float*>(inputBuffer);
    
    if (in == nullptr || streamData == nullptr) {
        return paContinue;
    }
    
    // Escrever no ring buffer
    size_t totalSamples = framesPerBuffer * streamData->channels;
    size_t written = streamData->ringBuffer->write(in, totalSamples);
    
    // Aviso se buffer encher
    if (written < totalSamples) {
        std::cerr << "[AudioListener] Warning: Ring buffer overflow, dropped " 
                  << (totalSamples - written) << " samples" << std::endl;
    }
    
    return paContinue;
}

// Implementação da classe AudioListener

AudioListener::AudioListener()
    : _dispositivoAudio(nullptr), _estaCapturando(false), 
      _taxaAmostragem(16000), _canais(1), _tamanhoBuffer(960),
      _nomeDispositivo("BlackHole"), _indiceDispositivo(-1) {
    // Inicializar PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        throw AudioException("Falha ao inicializar PortAudio: " + 
                           std::string(Pa_GetErrorText(err)));
    }
}

AudioListener::AudioListener(int taxaAmostragem, int canais, int tamanhoBuffer)
    : _dispositivoAudio(nullptr), _estaCapturando(false), 
      _taxaAmostragem(taxaAmostragem), _canais(canais), _tamanhoBuffer(tamanhoBuffer),
      _nomeDispositivo("BlackHole"), _indiceDispositivo(-1) {
    // Inicializar PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        throw AudioException("Falha ao inicializar PortAudio: " + 
                           std::string(Pa_GetErrorText(err)));
    }
}

AudioListener::~AudioListener() {
    pararCaptura();
    
    // Cleanup: liberar stream data se existir
    if (_dispositivoAudio != nullptr) {
        AudioStreamData* streamData = static_cast<AudioStreamData*>(_dispositivoAudio);
        delete streamData->ringBuffer;
        delete streamData;
    }
    
    // Terminar PortAudio
    Pa_Terminate();
}

int AudioListener::configurarDispositivo() {
    int numDevices = Pa_GetDeviceCount();
    
    if (numDevices < 0) {
        std::cerr << "[AudioListener] Erro ao obter devices: " 
                  << Pa_GetErrorText(numDevices) << std::endl;
        return -1;
    }
    
    // Se índice foi especificado diretamente, usar ele
    if (_indiceDispositivo >= 0) {
        if (_indiceDispositivo >= numDevices) {
            std::cerr << "[AudioListener] Índice de device inválido: " << _indiceDispositivo << std::endl;
            return -1;
        }
        
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(_indiceDispositivo);
        if (deviceInfo == nullptr || deviceInfo->maxInputChannels < _canais) {
            std::cerr << "[AudioListener] Device não suporta " << _canais << " canais de entrada" << std::endl;
            return -1;
        }
        
        std::cout << "[AudioListener] Usando device #" << _indiceDispositivo 
                  << ": " << deviceInfo->name << std::endl;
        return _indiceDispositivo;
    }
    
    // Buscar por nome
    if (!_nomeDispositivo.empty()) {
        for (int i = 0; i < numDevices; i++) {
            const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
            if (deviceInfo == nullptr) continue;
            
            std::string deviceName(deviceInfo->name);
            if (deviceName.find(_nomeDispositivo) != std::string::npos && 
                deviceInfo->maxInputChannels >= _canais) {
                std::cout << "[AudioListener] Device '" << _nomeDispositivo << "': " 
                          << deviceInfo->name << " (#" << i << ")" << std::endl;
                return i;
            }
        }
        
        // Device não encontrado
        std::cerr << "[AudioListener] ⚠️  AVISO: Device '" << _nomeDispositivo 
                  << "' NÃO encontrado!" << std::endl;
        std::cerr << "[AudioListener] ⚠️  Para capturar áudio do SISTEMA, você precisa:" << std::endl;
        std::cerr << "[AudioListener]     1. Instalar BlackHole: brew install blackhole-2ch" << std::endl;
        std::cerr << "[AudioListener]     2. Configurar como dispositivo de saída nas Preferências do Sistema" << std::endl;
        std::cerr << "[AudioListener]     3. Ou usar setDispositivoPorNome() para especificar outro device de loopback" << std::endl;
        std::cerr << "[AudioListener]" << std::endl;
        std::cerr << "[AudioListener] Devices disponíveis:" << std::endl;
        std::cerr << listarDispositivos() << std::endl;
        
        return -1;
    }
    
    // Nenhum device especificado - erro
    std::cerr << "[AudioListener] Nenhum dispositivo configurado" << std::endl;
    return -1;
}

bool AudioListener::iniciarCaptura() {
    if (_estaCapturando) {
        std::cerr << "[AudioListener] Captura já está ativa" << std::endl;
        return false;
    }
    
    // Configurar e encontrar device
    int deviceIndex = configurarDispositivo();
    if (deviceIndex < 0) {
        throw AudioException("Dispositivo de áudio não encontrado. Configure o BlackHole ou use setDispositivoPorNome().");
    }
    
    const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(deviceIndex);
    if (deviceInfo == nullptr) {
        throw AudioException("Device inválido");
    }
    
    // Configurar parâmetros de entrada
    PaStreamParameters inputParams;
    inputParams.device = deviceIndex;
    inputParams.channelCount = _canais;
    inputParams.sampleFormat = paFloat32;
    inputParams.suggestedLatency = deviceInfo->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;
    
    // Verificar se formato é suportado
    PaError err = Pa_IsFormatSupported(&inputParams, nullptr, _taxaAmostragem);
    if (err != paFormatIsSupported) {
        throw AudioException("Formato de áudio não suportado: " + 
                           std::string(Pa_GetErrorText(err)));
    }
    
    // Criar ring buffer (5 segundos de capacidade)
    size_t ringBufferSize = _taxaAmostragem * _canais * 5;
    RingBuffer<float>* ringBuffer = new RingBuffer<float>(ringBufferSize);
    
    // Criar stream data
    AudioStreamData* streamData = new AudioStreamData;
    streamData->ringBuffer = ringBuffer;
    streamData->callback = _callback;
    streamData->hasCallback = (_callback != nullptr);
    streamData->channels = _canais;
    streamData->paStream = nullptr;  // será setado após abrir o stream
    
    _dispositivoAudio = streamData;
    
    // Abrir stream
    PaStream* stream = nullptr;
    err = Pa_OpenStream(
        &stream,
        &inputParams,
        nullptr,  // sem saída
        _taxaAmostragem,
        _tamanhoBuffer,
        paClipOff,
        portAudioCallback,
        streamData
    );
    
    if (err != paNoError) {
        delete ringBuffer;
        delete streamData;
        _dispositivoAudio = nullptr;
        throw AudioException("Falha ao abrir stream de áudio: " + 
                           std::string(Pa_GetErrorText(err)));
    }
    
    // Guardar ponteiro do stream
    streamData->paStream = stream;
    
    // Iniciar stream
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        Pa_CloseStream(stream);
        delete ringBuffer;
        delete streamData;
        _dispositivoAudio = nullptr;
        throw AudioException("Falha ao iniciar stream de áudio: " + 
                           std::string(Pa_GetErrorText(err)));
    }
    
    _estaCapturando = true;
    _bufferAudio.clear();
    
    std::cout << "[AudioListener] Captura iniciada: " << _taxaAmostragem << " Hz, " 
              << _canais << " canal(is), buffer " << _tamanhoBuffer << " frames" << std::endl;
    
    return true;
}

void AudioListener::pararCaptura() {
    if (!_estaCapturando) {
        return;
    }
    
    _estaCapturando = false;
    
    if (_dispositivoAudio != nullptr) {
        AudioStreamData* streamData = static_cast<AudioStreamData*>(_dispositivoAudio);
        PaStream* stream = static_cast<PaStream*>(streamData->paStream);
        
        if (stream != nullptr) {
            // Parar stream
            PaError err = Pa_StopStream(stream);
            if (err != paNoError) {
                std::cerr << "[AudioListener] Aviso ao parar stream: " 
                          << Pa_GetErrorText(err) << std::endl;
            }
            
            // Fechar stream
            err = Pa_CloseStream(stream);
            if (err != paNoError) {
                std::cerr << "[AudioListener] Aviso ao fechar stream: " 
                          << Pa_GetErrorText(err) << std::endl;
            }
            
            streamData->paStream = nullptr;
        }
    }
    
    std::cout << "[AudioListener] Captura parada" << std::endl;
}

std::vector<float> AudioListener::obterAudio() const {
    if (_dispositivoAudio == nullptr) {
        return std::vector<float>();
    }
    
    AudioStreamData* streamData = static_cast<AudioStreamData*>(_dispositivoAudio);
    RingBuffer<float>* ringBuffer = streamData->ringBuffer;
    
    size_t available = ringBuffer->available();
    if (available == 0) {
        return std::vector<float>();
    }
    
    std::vector<float> result(available);
    size_t read = ringBuffer->read(result.data(), available);
    result.resize(read);
    
    return result;
}

bool AudioListener::estaCapturando() const {
    return _estaCapturando;
}

void AudioListener::setCallback(std::function<void(const std::vector<float>&)> callback) {
    _callback = std::move(callback);
    
    // Atualizar no streamData se já existir
    if (_dispositivoAudio != nullptr) {
        AudioStreamData* streamData = static_cast<AudioStreamData*>(_dispositivoAudio);
        streamData->callback = _callback;
        streamData->hasCallback = (_callback != nullptr);
    }
}

int AudioListener::getTaxaAmostragem() const { 
    return _taxaAmostragem; 
}

int AudioListener::getCanais() const { 
    return _canais; 
}

void AudioListener::callbackAudioInterno(const float* dados, int tamanho) {
    // Esta função não é mais usada diretamente
    // O callback agora é o portAudioCallback estático
    (void)dados;
    (void)tamanho;
}

void AudioListener::setDispositivoPorNome(const std::string& nome) {
    if (_estaCapturando) {
        std::cerr << "[AudioListener] Não é possível mudar o device durante a captura" << std::endl;
        return;
    }
    _nomeDispositivo = nome;
    _indiceDispositivo = -1;  // Resetar índice
    std::cout << "[AudioListener] Device configurado por nome: " << nome << std::endl;
}

void AudioListener::setDispositivoPorIndice(int indice) {
    if (_estaCapturando) {
        std::cerr << "[AudioListener] Não é possível mudar o device durante a captura" << std::endl;
        return;
    }
    _indiceDispositivo = indice;
    _nomeDispositivo.clear();  // Resetar nome
    std::cout << "[AudioListener] Device configurado por índice: " << indice << std::endl;
}

std::string AudioListener::listarDispositivos() {
    // Inicializar PortAudio se necessário
    static bool paInitialized = false;
    if (!paInitialized) {
        PaError err = Pa_Initialize();
        if (err != paNoError) {
            return "Erro ao inicializar PortAudio: " + std::string(Pa_GetErrorText(err));
        }
        paInitialized = true;
    }
    
    std::string result;
    int numDevices = Pa_GetDeviceCount();
    
    if (numDevices < 0) {
        return "Erro ao obter devices: " + std::string(Pa_GetErrorText(numDevices));
    }
    
    result += "\nDevices de entrada disponíveis:\n";
    result += std::string(70, '=') + "\n";
    
    bool foundInput = false;
    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo == nullptr || deviceInfo->maxInputChannels == 0) continue;
        
        foundInput = true;
        result += "Device #" + std::to_string(i) + ": " + deviceInfo->name + "\n";
        result += "  - Canais de entrada: " + std::to_string(deviceInfo->maxInputChannels) + "\n";
        result += "  - Sample rate padrão: " + std::to_string((int)deviceInfo->defaultSampleRate) + " Hz\n";
        
        // Destacar se for device de loopback conhecido
        std::string deviceName(deviceInfo->name);
        if (deviceName.find("BlackHole") != std::string::npos) {
            result += "  🎯 ** Device de loopback (captura áudio do sistema) **\n";
        } else if (deviceName.find("Loopback") != std::string::npos || 
                   deviceName.find("Soundflower") != std::string::npos) {
            result += "  🎯 ** Possível device de loopback **\n";
        }
        result += "\n";
    }
    
    if (!foundInput) {
        result += "Nenhum device de entrada encontrado.\n";
    }
    
    result += std::string(70, '=') + "\n";
    return result;
}

bool AudioListener::dispositivoExiste(const std::string& nome) {
    // Inicializar PortAudio se necessário
    static bool paInitialized = false;
    if (!paInitialized) {
        PaError err = Pa_Initialize();
        if (err != paNoError) {
            return false;
        }
        paInitialized = true;
    }
    
    int numDevices = Pa_GetDeviceCount();
    if (numDevices < 0) return false;
    
    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo == nullptr) continue;
        
        std::string deviceName(deviceInfo->name);
        if (deviceName.find(nome) != std::string::npos && 
            deviceInfo->maxInputChannels > 0) {
            return true;
        }
    }
    
    return false;
}
