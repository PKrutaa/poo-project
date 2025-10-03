// Implementação baseada em libcurl (CURL::libcurl)
#include "../design/HttpClient.h"
#include <curl/curl.h>
#include <sstream>

namespace {
    size_t writeToString(void* contents, size_t size, size_t nmemb, void* userp) {
        size_t total = size * nmemb;
        std::string* s = static_cast<std::string*>(userp);
        s->append(static_cast<char*>(contents), total);
        return total;
    }

    std::string urlEncode(CURL* curl, const std::string& value) {
        if (!curl) return value;
        char* out = curl_easy_escape(curl, value.c_str(), static_cast<int>(value.size()));
        if (!out) return value;
        std::string encoded(out);
        curl_free(out);
        return encoded;
    }
}

HttpClient::HttpClient() : _timeoutSegundos(10) {}
HttpClient::HttpClient(const std::string& baseURL) : _baseURL(baseURL), _timeoutSegundos(10) {}
HttpClient::~HttpClient() = default;

std::string HttpClient::montarURL(const std::string& endpoint, const std::map<std::string, std::string>& parametros) const {
    std::string base;
    if (_baseURL.empty()) {
        base = endpoint;
    } else {
        if (!endpoint.empty() && endpoint[0] == '/') base = _baseURL + endpoint;
        else if (endpoint.empty()) base = _baseURL;
        else base = _baseURL + "/" + endpoint;
    }

    if (parametros.empty()) return base;

    // Para encoding precisamos de um CURL temporário
    CURL* curl = curl_easy_init();
    if (!curl) return base;

    std::ostringstream oss;
    oss << base;
    oss << (base.find('?') == std::string::npos ? '?' : '&');
    bool first = true;
    for (const auto& [k, v] : parametros) {
        if (!first) oss << '&';
        first = false;
        oss << urlEncode(curl, k) << '=' << urlEncode(curl, v);
    }
    curl_easy_cleanup(curl);
    return oss.str();
}

void* HttpClient::prepararCabecalhos(const std::map<std::string, std::string>& cabecalhos) const {
    struct curl_slist* list = nullptr;
    for (const auto& kv : cabecalhos) {
        std::string header = kv.first + ": " + kv.second;
        list = curl_slist_append(list, header.c_str());
    }
    return list;
}

static RespostaHTTP makeResponse(CURLcode code, long httpCode, const std::string& body, const std::map<std::string, std::string>& headers) {
    RespostaHTTP r;
    r.codigoStatus = static_cast<int>(httpCode);
    r.corpo = body;
    r.cabecalhos = headers;
    r.sucesso = (code == CURLE_OK) && (httpCode >= 200 && httpCode < 300);
    return r;
}

RespostaHTTP HttpClient::get(const std::string& endpoint, const std::map<std::string, std::string>& parametros, const std::map<std::string, std::string>& cabecalhos) {
    CURL* curl = curl_easy_init();
    if (!curl) return {0, std::string(), {}, false};

    // Merge headers: padrão + específicos
    std::map<std::string, std::string> allHeaders = _cabecalhosPadrao;
    allHeaders.insert(cabecalhos.begin(), cabecalhos.end());

    std::string url = montarURL(endpoint, parametros);
    std::string body;
    long httpCode = 0;

    struct curl_slist* headerList = static_cast<curl_slist*>(prepararCabecalhos(allHeaders));

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeToString);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, _timeoutSegundos);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, _timeoutSegundos);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    if (headerList) curl_slist_free_all(headerList);
    curl_easy_cleanup(curl);

    return makeResponse(res, httpCode, body, {});
}

RespostaHTTP HttpClient::post(const std::string& endpoint, const std::string& dados, const std::map<std::string, std::string>& cabecalhos) {
    CURL* curl = curl_easy_init();
    if (!curl) return {0, std::string(), {}, false};

    std::map<std::string, std::string> allHeaders = _cabecalhosPadrao;
    allHeaders.insert(cabecalhos.begin(), cabecalhos.end());
    if (allHeaders.find("Content-Type") == allHeaders.end()) {
        // JSON por padrão
        allHeaders["Content-Type"] = "application/json";
    }

    std::string url = montarURL(endpoint);
    std::string body;
    long httpCode = 0;

    struct curl_slist* headerList = static_cast<curl_slist*>(prepararCabecalhos(allHeaders));

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, dados.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(dados.size()));
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeToString);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, _timeoutSegundos);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, _timeoutSegundos);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    if (headerList) curl_slist_free_all(headerList);
    curl_easy_cleanup(curl);

    return makeResponse(res, httpCode, body, {});
}

RespostaHTTP HttpClient::uploadArquivo(const std::string& endpoint, const std::vector<uint8_t>& dadosArquivo, const std::string& nomeArquivo, const std::string& tipoConteudo, const std::map<std::string, std::string>& cabecalhos) {
    CURL* curl = curl_easy_init();
    if (!curl) return {0, std::string(), {}, false};

    std::map<std::string, std::string> allHeaders = _cabecalhosPadrao;
    allHeaders.insert(cabecalhos.begin(), cabecalhos.end());

    std::string url = montarURL(endpoint);
    std::string body;
    long httpCode = 0;

    struct curl_slist* headerList = static_cast<curl_slist*>(prepararCabecalhos(allHeaders));

    curl_mime* mime = curl_mime_init(curl);
    curl_mimepart* part = curl_mime_addpart(mime);
    curl_mime_name(part, "file");
    curl_mime_filename(part, nomeArquivo.c_str());
    curl_mime_type(part, tipoConteudo.c_str());
    curl_mime_data(part, reinterpret_cast<const char*>(dadosArquivo.data()), dadosArquivo.size());

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeToString);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, _timeoutSegundos);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, _timeoutSegundos);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    if (headerList) curl_slist_free_all(headerList);
    if (mime) curl_mime_free(mime);
    curl_easy_cleanup(curl);

    return makeResponse(res, httpCode, body, {});
}

void HttpClient::setBaseURL(const std::string& baseURL) { _baseURL = baseURL; }
void HttpClient::setCabecalhoPadrao(const std::string& chave, const std::string& valor) { _cabecalhosPadrao[chave] = valor; }
void HttpClient::setTimeout(int segundos) { _timeoutSegundos = segundos; }

bool HttpClient::testarConectividade(const std::string& endpoint) const {
    CURL* curl = curl_easy_init();
    if (!curl) return false;
    std::string url;
    if (endpoint.empty()) url = _baseURL;
    else url = (_baseURL.empty() ? endpoint : (_baseURL + endpoint));
    long httpCode = 0;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, _timeoutSegundos);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, _timeoutSegundos);
    CURLcode res = curl_easy_perform(curl);
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    curl_easy_cleanup(curl);
    return (res == CURLE_OK) && (httpCode >= 200 && httpCode < 400);
}

std::string HttpClient::getBaseURL() const { return _baseURL; }



