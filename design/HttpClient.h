#pragma once

#include <string>
#include <map>
#include <vector>

/**
 * @brief Estrutura para resposta HTTP
 */
struct RespostaHTTP {
    int codigoStatus;                          ///< Código de status HTTP
    std::string corpo;                         ///< Corpo da resposta
    std::map<std::string, std::string> cabecalhos; ///< Cabeçalhos da resposta
    bool sucesso;                              ///< Indica se a requisição foi bem-sucedida
};

/**
 * @brief Classe para realizar requisições HTTP para APIs externas
 * 
 * Esta classe encapsula a funcionalidade de comunicação HTTP,
 * fornecendo interface simplificada para as classes de STT, tradução e TTS.
 */
class HttpClient {
private:
    std::string _baseURL;                      ///< URL base da API
    std::map<std::string, std::string> _cabecalhosPadrao; ///< Cabeçalhos padrão
    int _timeoutSegundos;                      ///< Timeout para requisições
    
    /**
     * @brief Monta URL completa com parâmetros
     * @param endpoint Endpoint da API
     * @param parametros Parâmetros de query string
     * @return URL completa
     */
    std::string montarURL(const std::string& endpoint, 
                         const std::map<std::string, std::string>& parametros = {}) const;
    
    /**
     * @brief Converte map de cabeçalhos para formato interno
     * @param cabecalhos Map com cabeçalhos
     * @return Cabeçalhos em formato para libcurl
     */
    void* prepararCabecalhos(const std::map<std::string, std::string>& cabecalhos) const;

public:
    /**
     * @brief Construtor padrão
     */
    HttpClient();
    
    /**
     * @brief Construtor com URL base
     * @param baseURL URL base da API
     */
    explicit HttpClient(const std::string& baseURL);
    
    /**
     * @brief Destrutor
     */
    ~HttpClient();
    
    /**
     * @brief Realiza requisição GET
     * @param endpoint Endpoint da API
     * @param parametros Parâmetros de query string
     * @param cabecalhos Cabeçalhos adicionais
     * @return Resposta HTTP
     */
    RespostaHTTP get(const std::string& endpoint, 
                    const std::map<std::string, std::string>& parametros = {},
                    const std::map<std::string, std::string>& cabecalhos = {});
    
    /**
     * @brief Realiza requisição POST
     * @param endpoint Endpoint da API
     * @param dados Dados para enviar no corpo da requisição
     * @param cabecalhos Cabeçalhos adicionais
     * @return Resposta HTTP
     */
    RespostaHTTP post(const std::string& endpoint, 
                     const std::string& dados,
                     const std::map<std::string, std::string>& cabecalhos = {});
    
    /**
     * @brief Realiza upload de arquivo (para áudio)
     * @param endpoint Endpoint da API
     * @param dadosArquivo Dados do arquivo em formato binário
     * @param nomeArquivo Nome do arquivo
     * @param tipoConteudo Tipo MIME do arquivo
     * @param cabecalhos Cabeçalhos adicionais
     * @return Resposta HTTP
     */
    RespostaHTTP uploadArquivo(const std::string& endpoint,
                              const std::vector<uint8_t>& dadosArquivo,
                              const std::string& nomeArquivo,
                              const std::string& tipoConteudo,
                              const std::map<std::string, std::string>& cabecalhos = {});
    
    /**
     * @brief Define URL base da API
     * @param baseURL Nova URL base
     */
    void setBaseURL(const std::string& baseURL);
    
    /**
     * @brief Define cabeçalho padrão (ex: Authorization)
     * @param chave Nome do cabeçalho
     * @param valor Valor do cabeçalho
     */
    void setCabecalhoPadrao(const std::string& chave, const std::string& valor);
    
    /**
     * @brief Define timeout para requisições
     * @param segundos Timeout em segundos
     */
    void setTimeout(int segundos);
    
    /**
     * @brief Testa conectividade com a API
     * @param endpoint Endpoint para teste (padrão: "/")
     * @return true se conseguiu conectar
     */
    bool testarConectividade(const std::string& endpoint = "/") const;
    
    /**
     * @brief Obtém URL base atual
     * @return URL base da API
     */
    std::string getBaseURL() const;
};
