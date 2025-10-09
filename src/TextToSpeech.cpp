#include "../design/TextToSpeech.h"
#include "../design/Exceptions.h"
#include "../design/HttpClient.h"
#include <cstdlib>
#include <sstream>
#include <map>
#include <iostream>

// Mapeamento de idiomas para vozes do macOS
static const std::map<std::string, std::string> VOICE_MAP = {
    {"pt", "Luciana"},
    {"pt-BR", "Luciana"},
    {"pt_BR", "Luciana"},
    {"por", "Luciana"},
    {"portuguese", "Luciana"},
    
    {"en", "Samantha"},
    {"en-US", "Samantha"},
    {"en_US", "Samantha"},
    {"eng", "Samantha"},
    {"english", "Samantha"},
};

// Converte velocidade (0.5-2.0) para WPM do say (100-300 wpm; padrão 175)
int velocidadeParaWPM(float velocidade) {
    // velocidade 0.5 = 120 wpm (lento)
    // velocidade 1.0 = 175 wpm (normal)
    // velocidade 2.0 = 300 wpm (rápido)
    int wpm = static_cast<int>(120 + (velocidade - 0.5f) * 120.0f);
    
    // Limitar entre 100 e 300
    if (wpm < 100) wpm = 100;
    if (wpm > 300) wpm = 300;
    
    return wpm;
}

// Escapar caracteres especiais para shell
std::string escapeForShell(const std::string& text) {
    std::string escaped;
    for (char c : text) {
        if (c == '"' || c == '\\' || c == '$' || c == '`') {
            escaped += '\\';
        }
        escaped += c;
    }
    return escaped;
}

TextToSpeech::TextToSpeech(const std::string& apiKey)
    : _apiKey(apiKey), _tipoVoz(TipoVoz::FEMININA), _velocidade(1.0f), 
      _idioma("pt-BR"), _dispositivoSaida(nullptr), _audioDeviceId(-1) {
    // Para MVP com say, não precisamos de API key
    // Mas mantemos compatibilidade com interface
}

TextToSpeech::TextToSpeech(const std::string& apiKey, const std::string& idioma, TipoVoz tipoVoz)
    : _apiKey(apiKey), _tipoVoz(tipoVoz), _velocidade(1.0f), 
      _idioma(idioma), _dispositivoSaida(nullptr), _audioDeviceId(-1) {
}

TextToSpeech::~TextToSpeech() {
    // Cleanup se necessário
}

bool TextToSpeech::validarTexto(const std::string& texto) const {
    if (texto.empty()) return false;
    if (texto.length() > 5000) return false;  // Limite arbitrário
    return true;
}

std::string TextToSpeech::tipoVozParaString(TipoVoz tipo) const {
    // Para say do macOS, usar vozes padrão do sistema
    switch (tipo) {
        case TipoVoz::FEMININA:
            return (_idioma.find("pt") != std::string::npos) ? "Luciana" : "Samantha";
        case TipoVoz::MASCULINA:
            return (_idioma.find("pt") != std::string::npos) ? "Felipe" : "Alex";
        case TipoVoz::INFANTIL:
            return "Alice";  // Inglês
        case TipoVoz::ROBOTICA:
            return "Zarvox";
        default:
            return "Luciana";
    }
}

void TextToSpeech::converterEReproduzir(const std::string& texto) {
    if (!validarTexto(texto)) {
        throw TTSException("Texto inválido para síntese");
    }
    
    // Obter voz baseada no idioma
    std::string voice;
    auto it = VOICE_MAP.find(_idioma);
    if (it != VOICE_MAP.end()) {
        voice = it->second;
    } else {
        // Fallback para tipo de voz
        voice = tipoVozParaString(_tipoVoz);
    }
    
    // Converter velocidade para WPM
    int wpm = velocidadeParaWPM(_velocidade);
    
    // Escapar texto para shell
    std::string escapedText = escapeForShell(texto);
    
    // Construir comando say
    std::ostringstream cmd;
    cmd << "say ";
    // Se usuário definiu um device ID, usar -a <ID> (Audio device by ID)
    if (_audioDeviceId >= 0) {
        cmd << "-a " << _audioDeviceId << " ";
    }
    cmd << "-v \"" << voice << "\" -r " << wpm << " \"" << escapedText << "\"";
    
    // Executar
    int result = system(cmd.str().c_str());
    
    if (result != 0) {
        throw TTSException("Falha ao executar síntese de voz");
    }
}

std::vector<float> TextToSpeech::converter(const std::string& texto) {
    
    throw TTSException("Método converter() não implementado no MVP. Use converterEReproduzir().");
}

std::vector<uint8_t> TextToSpeech::chamarAPITTS(const std::string& texto) {
    // Não usado no MVP com say
    (void)texto;
    return std::vector<uint8_t>();
}

std::vector<float> TextToSpeech::converterParaFloat(const std::vector<uint8_t>& dadosBinarios) const {
    // Não usado no MVP com say
    (void)dadosBinarios;
    return std::vector<float>();
}

bool TextToSpeech::configurarDispositivoSaida() {
    // say usa dispositivo de saída padrão do sistema
    return true;
}

bool TextToSpeech::reproduzirAudioDireto(const std::vector<float>& audioSintetizado) {
    // Não usado no MVP com say
    (void)audioSintetizado;
    return false;
}

void TextToSpeech::setTipoVoz(TipoVoz tipo) {
    _tipoVoz = tipo;
}

void TextToSpeech::setVelocidade(float velocidade) {
    // Clampar entre 0.5 e 2.0
    if (velocidade < 0.5f) velocidade = 0.5f;
    if (velocidade > 2.0f) velocidade = 2.0f;
    _velocidade = velocidade;
}

void TextToSpeech::setVolume(float volume) {
    // say não suporta controle de volume diretamente
    // Volume é controlado pelo sistema
    // Para implementar, poderíamos usar osascript para ajustar volume do sistema
    (void)volume;
}

void TextToSpeech::setIdioma(const std::string& idioma) {
    _idioma = idioma;
}

TipoVoz TextToSpeech::getTipoVoz() const {
    return _tipoVoz;
}

float TextToSpeech::getVelocidade() const {
    return _velocidade;
}

std::string TextToSpeech::getIdioma() const {
    return _idioma;
}

bool TextToSpeech::testarConexaoAPI() const {
    // Testar se say está disponível
    int result = system("which say > /dev/null 2>&1");
    return result == 0;
}

std::vector<TipoVoz> TextToSpeech::obterVozesDisponiveis(const std::string& idioma) const {
    // Para MVP, retornar vozes básicas
    (void)idioma;
    return {TipoVoz::FEMININA, TipoVoz::MASCULINA};
}

void TextToSpeech::setAudioDeviceId(int deviceId) {
    _audioDeviceId = deviceId;  // -1 usa padrão do sistema
}
