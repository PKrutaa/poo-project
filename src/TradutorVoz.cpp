#include "../design/TradutorVoz.h"

TradutorVoz::TradutorVoz()
    : _audioListener(new AudioListener()),
      _speechToText(nullptr),
      _translator(nullptr),
      _textToSpeech(nullptr),
      _sistemaInicializado(false),
      _traducaoAtiva(false) {}

TradutorVoz::TradutorVoz(const ConfiguracaoSistema& config)
    : _audioListener(new AudioListener()),
      _speechToText(nullptr),
      _translator(nullptr),
      _textToSpeech(nullptr),
      _configuracao(config),
      _sistemaInicializado(false),
      _traducaoAtiva(false) {}

TradutorVoz::~TradutorVoz() {
    try { pararTraducaoTempoReal(); } catch (...) {}
}

bool TradutorVoz::inicializar() {
    _sistemaInicializado = true;
    return true;
}

void TradutorVoz::iniciarTraducaoTempoReal() {
    if (!_sistemaInicializado) return;
    _traducaoAtiva = true;
}

void TradutorVoz::pararTraducaoTempoReal() {
    _traducaoAtiva = false;
}

void TradutorVoz::configurarIdiomas(const std::string& origem, const std::string& destino) {
    _configuracao.idiomaOrigem = origem;
    _configuracao.idiomaDestino = destino;
}

void TradutorVoz::inverterIdiomas() {
    std::swap(_configuracao.idiomaOrigem, _configuracao.idiomaDestino);
}

std::vector<EntradaHistorico> TradutorVoz::obterHistorico() const {
    return _historico;
}

void TradutorVoz::limparHistorico() {
    std::lock_guard<std::mutex> lk(_mutexHistorico);
    _historico.clear();
}

bool TradutorVoz::estaPronto() const { return _sistemaInicializado.load(); }
bool TradutorVoz::estaRodando() const { return _traducaoAtiva.load(); }

std::string TradutorVoz::obterStatusSistema() const {
    return std::string("Inicializado: ") + (estaPronto() ? "sim" : "não") +
           ", Rodando: " + (estaRodando() ? "sim" : "não") +
           ", Idiomas: " + _configuracao.idiomaOrigem + "→" + _configuracao.idiomaDestino;
}

bool TradutorVoz::testarConectividade() const {
    return true;
}

ConfiguracaoSistema TradutorVoz::obterConfiguracoes() const {
    return _configuracao;
}

bool TradutorVoz::atualizarConfiguracoes(const ConfiguracaoSistema& novaConfig) {
    ConfiguracaoSistema cfg = novaConfig;
    if (cfg.velocidadeFala < 0.5f) cfg.velocidadeFala = 0.5f;
    if (cfg.velocidadeFala > 2.0f) cfg.velocidadeFala = 2.0f;
    if (cfg.volumeAudio < 0.0f) cfg.volumeAudio = 0.0f;
    if (cfg.volumeAudio > 1.0f) cfg.volumeAudio = 1.0f;
    if (cfg.duracaoBatch < 0.2f) cfg.duracaoBatch = 0.2f;
    if (cfg.duracaoBatch > 5.0f) cfg.duracaoBatch = 5.0f;

    _configuracao = cfg;
    if (_textToSpeech) {
        _textToSpeech->setVelocidade(_configuracao.velocidadeFala);
        _textToSpeech->setVolume(_configuracao.volumeAudio);
    }
    return true;
}

void TradutorVoz::setDuracaoBatch(float duracao) {
    if (duracao < 0.2f) duracao = 0.2f;
    if (duracao > 5.0f) duracao = 5.0f;
    _configuracao.duracaoBatch = duracao;
}

float TradutorVoz::getDuracaoBatch() const {
    return _configuracao.duracaoBatch;
}

void TradutorVoz::setVelocidadeFala(float velocidade) {
    if (velocidade < 0.5f) velocidade = 0.5f;
    if (velocidade > 2.0f) velocidade = 2.0f;
    _configuracao.velocidadeFala = velocidade;
    if (_textToSpeech) {
        _textToSpeech->setVelocidade(velocidade);
    }
}

float TradutorVoz::getVelocidadeFala() const {
    return _configuracao.velocidadeFala;
}

void TradutorVoz::setVolumeAudio(float volume) {
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;
    _configuracao.volumeAudio = volume;
    if (_textToSpeech) {
        _textToSpeech->setVolume(volume);
    }
}

float TradutorVoz::getVolumeAudio() const {
    return _configuracao.volumeAudio;
}


