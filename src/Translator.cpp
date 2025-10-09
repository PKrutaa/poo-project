#include "../design/Translator.h"
#include "../design/HttpClient.h"

Translator::Translator(const std::string& idiomaOrigem, const std::string& idiomaDestino)
    : _idiomaOrigem(idiomaOrigem), _idiomaDestino(idiomaDestino), _httpClient(new HttpClient()), _maxCacheSize(256) {}

Translator::Translator(const std::string& idiomaOrigem, const std::string& idiomaDestino, const std::string& apiKey)
    : _idiomaOrigem(idiomaOrigem), _idiomaDestino(idiomaDestino), _apiKey(apiKey), _httpClient(new HttpClient()), _maxCacheSize(256) {}

Translator::~Translator() = default;

std::string Translator::traduzir(const std::string& texto) {
    if (!validarTexto(texto)) return std::string();
    const std::string chave = gerarChaveCache(texto);
    auto it = _cache.find(chave);
    if (it != _cache.end()) return it->second;
    const std::string resposta = chamarAPITraducao(texto);
    const std::string traduzido = extrairTraducaoResposta(resposta);
    _cache[chave] = traduzido;
    limparCache();
    return traduzido;
}

void Translator::setIdiomaOrigem(const std::string& idioma) { _idiomaOrigem = idioma; }
void Translator::setIdiomaDestino(const std::string& idioma) { _idiomaDestino = idioma; }
std::string Translator::getIdiomaOrigem() const { return _idiomaOrigem; }
std::string Translator::getIdiomaDestino() const { return _idiomaDestino; }
void Translator::inverterIdiomas() { std::swap(_idiomaOrigem, _idiomaDestino); }
bool Translator::testarConexaoAPI() const { return true; }
std::vector<std::string> Translator::obterIdiomasSuportados() const { return {"pt-BR", "en-US"}; }
void Translator::limparCacheTraducoes() { _cache.clear(); }
std::pair<int, int> Translator::obterEstatisticasCache() const { return {_cache.size(), 0}; }

std::string Translator::chamarAPITraducao(const std::string& texto) { return std::string(); }
bool Translator::validarTexto(const std::string& texto) const { return !texto.empty(); }
std::string Translator::extrairTraducaoResposta(const std::string& respostaJSON) { return std::string(); }
std::string Translator::gerarChaveCache(const std::string& texto) const { return _idiomaOrigem + "|" + _idiomaDestino + "|" + texto; }
void Translator::limparCache() { if ((int)_cache.size() > _maxCacheSize) _cache.clear(); }



