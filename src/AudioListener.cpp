#include "../design/AudioListener.h"

AudioListener::AudioListener()
    : _dispositivoAudio(nullptr), _estaCapturando(false), _taxaAmostragem(16000), _canais(1), _tamanhoBuffer(960) {}

AudioListener::AudioListener(int taxaAmostragem, int canais, int tamanhoBuffer)
    : _dispositivoAudio(nullptr), _estaCapturando(false), _taxaAmostragem(taxaAmostragem), _canais(canais), _tamanhoBuffer(tamanhoBuffer) {}

AudioListener::~AudioListener() {
    pararCaptura();
}

bool AudioListener::iniciarCaptura() {
    _estaCapturando = true;
    _bufferAudio.clear();
    return true;
}

void AudioListener::pararCaptura() {
    _estaCapturando = false;
}

std::vector<float> AudioListener::obterAudio() const {
    return _bufferAudio;
}

bool AudioListener::estaCapturando() const {
    return _estaCapturando;
}

void AudioListener::setCallback(std::function<void(const std::vector<float>&)> callback) {
    _callback = std::move(callback);
}

int AudioListener::getTaxaAmostragem() const { return _taxaAmostragem; }
int AudioListener::getCanais() const { return _canais; }

bool AudioListener::configurarDispositivo() { return true; }

void AudioListener::callbackAudioInterno(const float* dados, int tamanho) {
    if (!dados || tamanho <= 0) return;
    _bufferAudio.insert(_bufferAudio.end(), dados, dados + tamanho);
    if (_callback) {
        _callback(_bufferAudio);
    }
}


