#include "../design/HttpClient.h"

HttpClient::HttpClient() : _timeoutSegundos(10) {}
HttpClient::HttpClient(const std::string& baseURL) : _baseURL(baseURL), _timeoutSegundos(10) {}
HttpClient::~HttpClient() = default;

std::string HttpClient::montarURL(const std::string& endpoint, const std::map<std::string, std::string>& parametros) const {
    (void)parametros;
    if (_baseURL.empty()) return endpoint;
    if (!endpoint.empty() && endpoint[0] == '/') return _baseURL + endpoint;
    return _baseURL + "/" + endpoint;
}

void* HttpClient::prepararCabecalhos(const std::map<std::string, std::string>& cabecalhos) const { (void)cabecalhos; return nullptr; }

RespostaHTTP HttpClient::get(const std::string& endpoint, const std::map<std::string, std::string>& parametros, const std::map<std::string, std::string>& cabecalhos) {
    (void)parametros; (void)cabecalhos;
    return {200, std::string(), {}, true};
}

RespostaHTTP HttpClient::post(const std::string& endpoint, const std::string& dados, const std::map<std::string, std::string>& cabecalhos) {
    (void)endpoint; (void)dados; (void)cabecalhos;
    return {200, std::string(), {}, true};
}

RespostaHTTP HttpClient::uploadArquivo(const std::string& endpoint, const std::vector<uint8_t>& dadosArquivo, const std::string& nomeArquivo, const std::string& tipoConteudo, const std::map<std::string, std::string>& cabecalhos) {
    (void)endpoint; (void)dadosArquivo; (void)nomeArquivo; (void)tipoConteudo; (void)cabecalhos;
    return {200, std::string(), {}, true};
}

void HttpClient::setBaseURL(const std::string& baseURL) { _baseURL = baseURL; }
void HttpClient::setCabecalhoPadrao(const std::string& chave, const std::string& valor) { _cabecalhosPadrao[chave] = valor; }
void HttpClient::setTimeout(int segundos) { _timeoutSegundos = segundos; }
bool HttpClient::testarConectividade(const std::string& endpoint) const { (void)endpoint; return true; }
std::string HttpClient::getBaseURL() const { return _baseURL; }


