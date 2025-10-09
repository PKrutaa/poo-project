#include "../design/SpeechToText.h"
#include "../design/HttpClient.h"

SpeechToText::SpeechToText(const std::string& apiKey)
    : _apiKey(apiKey), _idioma("pt-BR"), _confiabilidadeMinima(0.0), _ultimaConfiabilidade(0.0), _httpClient(new HttpClient()) {}

SpeechToText::~SpeechToText() = default;

std::string SpeechToText::converter(const std::vector<float>& audio) {
    if (!validarAudio(audio)) {
        return std::string();
    }
    const std::string payload = formatarAudioParaAPI(audio);
    const std::string resposta = chamarAPISTT(audio);
    return extrairTextoResposta(resposta);
}

void SpeechToText::setIdioma(const std::string& idioma) { _idioma = idioma; }
std::string SpeechToText::getIdioma() const { return _idioma; }
void SpeechToText::setConfiabilidadeMinima(double confiabilidade) { _confiabilidadeMinima = confiabilidade; }
double SpeechToText::obterUltimaConfiabilidade() const { return _ultimaConfiabilidade; }
bool SpeechToText::testarConexaoAPI() const { return true; }

std::string SpeechToText::chamarAPISTT(const std::vector<float>& audio) { return std::string(); }
bool SpeechToText::validarAudio(const std::vector<float>& audio) const { return !audio.empty(); }
std::string SpeechToText::formatarAudioParaAPI(const std::vector<float>& audio) const { return std::string(); }
std::string SpeechToText::extrairTextoResposta(const std::string& respostaJSON) { return std::string(); }



