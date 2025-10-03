#include "../design/TextToSpeech.h"
#include "../design/HttpClient.h"

TextToSpeech::TextToSpeech(const std::string& apiKey)
    : _apiKey(apiKey), _tipoVoz(TipoVoz::FEMININA), _velocidade(1.0f), _idioma("en-US"), _httpClient(new HttpClient()), _dispositivoSaida(nullptr) {}

TextToSpeech::TextToSpeech(const std::string& apiKey, const std::string& idioma, TipoVoz tipoVoz)
    : _apiKey(apiKey), _tipoVoz(tipoVoz), _velocidade(1.0f), _idioma(idioma), _httpClient(new HttpClient()), _dispositivoSaida(nullptr) {}

TextToSpeech::~TextToSpeech() = default;

void TextToSpeech::converterEReproduzir(const std::string& texto) {
    (void)texto;
}

std::vector<float> TextToSpeech::converter(const std::string& texto) {
    (void)texto;
    return {};
}

void TextToSpeech::setTipoVoz(TipoVoz tipo) { _tipoVoz = tipo; }
void TextToSpeech::setVelocidade(float velocidade) { _velocidade = velocidade; }
void TextToSpeech::setVolume(float volume) { (void)volume; }
void TextToSpeech::setIdioma(const std::string& idioma) { _idioma = idioma; }
TipoVoz TextToSpeech::getTipoVoz() const { return _tipoVoz; }
float TextToSpeech::getVelocidade() const { return _velocidade; }
std::string TextToSpeech::getIdioma() const { return _idioma; }
bool TextToSpeech::testarConexaoAPI() const { return true; }
std::vector<TipoVoz> TextToSpeech::obterVozesDisponiveis(const std::string& idioma) const { (void)idioma; return {TipoVoz::FEMININA, TipoVoz::MASCULINA}; }
bool TextToSpeech::reproduzirAudioDireto(const std::vector<float>& audioSintetizado) { (void)audioSintetizado; return true; }

std::vector<uint8_t> TextToSpeech::chamarAPITTS(const std::string& texto) { (void)texto; return {}; }
bool TextToSpeech::validarTexto(const std::string& texto) const { return !texto.empty(); }
std::vector<float> TextToSpeech::converterParaFloat(const std::vector<uint8_t>& dadosBinarios) const { (void)dadosBinarios; return {}; }
std::string TextToSpeech::tipoVozParaString(TipoVoz tipo) const {
    switch (tipo) {
        case TipoVoz::MASCULINA: return "male";
        case TipoVoz::FEMININA: return "female";
        case TipoVoz::INFANTIL: return "child";
        case TipoVoz::ROBOTICA: return "robot";
    }
    return "female";
}
bool TextToSpeech::configurarDispositivoSaida() { return true; }


