/**
 * @file test_audio_capture.cpp
 * @brief Script para testar captura de áudio com PortAudio
 * 
 * Este script:
 * 1. Lista todos os devices de áudio disponíveis
 * 2. Tenta encontrar e usar o BlackHole
 * 3. Captura 5 segundos de áudio
 * 4. Mostra estatísticas básicas (nível RMS, picos)
 */

#include <portaudio.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <chrono>
#include <thread>

// Configurações de captura
constexpr int SAMPLE_RATE = 16000;  // 16 kHz como especificado no scope
constexpr int CHANNELS = 1;         // Mono
constexpr int FRAMES_PER_BUFFER = 960;  // ~60ms @ 16kHz
constexpr int CAPTURE_SECONDS = 5;

// Estrutura para dados do callback
struct AudioData {
    std::vector<float> samples;
    size_t totalFrames = 0;
    float maxPeak = 0.0f;
    double sumSquares = 0.0;
};

// Callback do PortAudio
static int audioCallback(const void* inputBuffer, void* outputBuffer,
                        unsigned long framesPerBuffer,
                        const PaStreamCallbackTimeInfo* timeInfo,
                        PaStreamCallbackFlags statusFlags,
                        void* userData) {
    (void)outputBuffer;
    (void)timeInfo;
    (void)statusFlags;
    
    AudioData* data = static_cast<AudioData*>(userData);
    const float* in = static_cast<const float*>(inputBuffer);
    
    if (in == nullptr) {
        std::cerr << "⚠️  Input buffer is null!" << std::endl;
        return paContinue;
    }
    
    // Copiar samples e calcular estatísticas
    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        float sample = in[i];
        data->samples.push_back(sample);
        
        // Atualizar estatísticas
        float absSample = std::abs(sample);
        if (absSample > data->maxPeak) {
            data->maxPeak = absSample;
        }
        data->sumSquares += sample * sample;
    }
    
    data->totalFrames += framesPerBuffer;
    
    return paContinue;
}

// Função para listar todos os devices
void listAudioDevices() {
    int numDevices = Pa_GetDeviceCount();
    if (numDevices < 0) {
        std::cerr << "❌ Erro ao obter devices: " << Pa_GetErrorText(numDevices) << std::endl;
        return;
    }
    
    std::cout << "\n📋 Devices de áudio disponíveis:\n";
    std::cout << std::string(70, '=') << "\n";
    
    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo == nullptr) continue;
        
        std::cout << "Device #" << i << ": " << deviceInfo->name << "\n";
        std::cout << "  - Canais de entrada: " << deviceInfo->maxInputChannels << "\n";
        std::cout << "  - Canais de saída: " << deviceInfo->maxOutputChannels << "\n";
        std::cout << "  - Sample rate padrão: " << deviceInfo->defaultSampleRate << " Hz\n";
        
        // Destacar se for BlackHole
        std::string deviceName(deviceInfo->name);
        if (deviceName.find("BlackHole") != std::string::npos) {
            std::cout << "  🎯 ** Este é um device BlackHole! **\n";
        }
        std::cout << "\n";
    }
    std::cout << std::string(70, '=') << "\n";
}

// Função para encontrar device por nome (contém substring)
int findDeviceByName(const std::string& searchName) {
    int numDevices = Pa_GetDeviceCount();
    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo == nullptr) continue;
        
        std::string deviceName(deviceInfo->name);
        if (deviceName.find(searchName) != std::string::npos && 
            deviceInfo->maxInputChannels > 0) {
            return i;
        }
    }
    return -1;
}

// Calcular RMS (Root Mean Square) level
float calculateRMS(const AudioData& data) {
    if (data.totalFrames == 0) return 0.0f;
    return std::sqrt(data.sumSquares / data.totalFrames);
}

// Converter RMS para dB
float rmsToDb(float rms) {
    if (rms <= 0.0f) return -96.0f;  // Silêncio
    return 20.0f * std::log10(rms);
}

int main() {
    std::cout << "🎤 Teste de Captura de Áudio - Tradutor de Voz\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    // Inicializar PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::cerr << "❌ Erro ao inicializar PortAudio: " << Pa_GetErrorText(err) << std::endl;
        return 1;
    }
    
    std::cout << "✅ PortAudio inicializado\n";
    std::cout << "   Versão: " << Pa_GetVersionText() << "\n\n";
    
    // Listar devices
    listAudioDevices();
    
    // Tentar encontrar BlackHole
    std::cout << "🔍 Procurando device BlackHole...\n";
    int deviceIndex = findDeviceByName("BlackHole");
    
    if (deviceIndex < 0) {
        std::cout << "⚠️  BlackHole não encontrado, usando device de entrada padrão\n";
        deviceIndex = Pa_GetDefaultInputDevice();
    } else {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(deviceIndex);
        std::cout << "✅ BlackHole encontrado: " << deviceInfo->name << " (device #" << deviceIndex << ")\n";
    }
    
    if (deviceIndex < 0) {
        std::cerr << "❌ Nenhum device de entrada disponível!\n";
        Pa_Terminate();
        return 1;
    }
    
    const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(deviceIndex);
    std::cout << "\n📍 Usando device: " << deviceInfo->name << "\n\n";
    
    // Configurar parâmetros de entrada
    PaStreamParameters inputParams;
    inputParams.device = deviceIndex;
    inputParams.channelCount = CHANNELS;
    inputParams.sampleFormat = paFloat32;
    inputParams.suggestedLatency = deviceInfo->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;
    
    // Verificar se os parâmetros são suportados
    err = Pa_IsFormatSupported(&inputParams, nullptr, SAMPLE_RATE);
    if (err != paFormatIsSupported) {
        std::cerr << "❌ Formato não suportado: " << Pa_GetErrorText(err) << std::endl;
        Pa_Terminate();
        return 1;
    }
    
    std::cout << "✅ Formato suportado: " << SAMPLE_RATE << " Hz, " 
              << CHANNELS << " canal(is), Float32\n\n";
    
    // Dados para captura
    AudioData audioData;
    audioData.samples.reserve(SAMPLE_RATE * CAPTURE_SECONDS);
    
    // Abrir stream
    PaStream* stream;
    err = Pa_OpenStream(
        &stream,
        &inputParams,
        nullptr,  // sem saída
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        paClipOff,
        audioCallback,
        &audioData
    );
    
    if (err != paNoError) {
        std::cerr << "❌ Erro ao abrir stream: " << Pa_GetErrorText(err) << std::endl;
        Pa_Terminate();
        return 1;
    }
    
    std::cout << "✅ Stream aberto com sucesso\n";
    
    // Iniciar captura
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        std::cerr << "❌ Erro ao iniciar stream: " << Pa_GetErrorText(err) << std::endl;
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }
    
    std::cout << "🎙️  Capturando áudio por " << CAPTURE_SECONDS << " segundos...\n";
    std::cout << "   (Fale algo ou reproduza áudio se estiver usando BlackHole)\n\n";
    
    // Mostrar progresso
    auto startTime = std::chrono::steady_clock::now();
    for (int i = 0; i < CAPTURE_SECONDS; i++) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "   " << (i + 1) << "s... ";
        std::cout << "Frames capturados: " << audioData.totalFrames << std::endl;
    }
    
    // Parar e fechar
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        std::cerr << "⚠️  Aviso ao parar stream: " << Pa_GetErrorText(err) << std::endl;
    }
    
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        std::cerr << "⚠️  Aviso ao fechar stream: " << Pa_GetErrorText(err) << std::endl;
    }
    
    Pa_Terminate();
    
    // Estatísticas
    std::cout << "\n📊 Estatísticas da captura:\n";
    std::cout << std::string(50, '-') << "\n";
    std::cout << "Total de frames capturados: " << audioData.totalFrames << "\n";
    std::cout << "Total de samples: " << audioData.samples.size() << "\n";
    std::cout << "Duração: " << (audioData.totalFrames / (float)SAMPLE_RATE) << " segundos\n";
    std::cout << "Pico máximo: " << std::fixed << std::setprecision(4) 
              << audioData.maxPeak << " (" << rmsToDb(audioData.maxPeak) << " dB)\n";
    
    float rms = calculateRMS(audioData);
    std::cout << "Nível RMS: " << rms << " (" << rmsToDb(rms) << " dB)\n";
    
    if (rms < 0.001f) {
        std::cout << "\n⚠️  Nível de áudio muito baixo! Possíveis causas:\n";
        std::cout << "   - Device errado selecionado\n";
        std::cout << "   - BlackHole não está configurado corretamente\n";
        std::cout << "   - Nenhum áudio sendo reproduzido\n";
    } else {
        std::cout << "\n✅ Áudio capturado com sucesso!\n";
    }
    
    std::cout << "\n🎉 Teste concluído!\n";
    
    return 0;
}

