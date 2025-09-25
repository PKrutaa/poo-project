#pragma once

#include <exception>
#include <string>

/**
 * @brief Classe base para todas as exceções do sistema de tradução
 */
class TradutorException : public std::exception {
protected:
    std::string _mensagem;                      ///< Mensagem de erro
    int _codigoErro;                           ///< Código numérico do erro
    
public:
    /**
     * @brief Construtor com mensagem de erro
     * @param mensagem Descrição do erro
     * @param codigo Código numérico do erro (padrão: -1)
     */
    explicit TradutorException(const std::string& mensagem, int codigo = -1);
    
    /**
     * @brief Destrutor virtual
     */
    virtual ~TradutorException() noexcept = default;
    
    /**
     * @brief Retorna a mensagem de erro
     * @return Mensagem de erro como C-string
     */
    const char* what() const noexcept override;
    
    /**
     * @brief Obtém o código de erro
     * @return Código numérico do erro
     */
    int obterCodigoErro() const noexcept;
};

/**
 * @brief Exceção específica para erros de captura de áudio
 */
class AudioException : public TradutorException {
public:
    explicit AudioException(const std::string& mensagem, int codigo = 1001);
};

/**
 * @brief Exceção específica para erros de Speech-to-Text
 */
class STTException : public TradutorException {
public:
    explicit STTException(const std::string& mensagem, int codigo = 2001);
};

/**
 * @brief Exceção específica para erros de tradução
 */
class TranslationException : public TradutorException {
public:
    explicit TranslationException(const std::string& mensagem, int codigo = 3001);
};

/**
 * @brief Exceção específica para erros de Text-to-Speech
 */
class TTSException : public TradutorException {
public:
    explicit TTSException(const std::string& mensagem, int codigo = 4001);
};

/**
 * @brief Exceção específica para erros de configuração do sistema
 */
class ConfigurationException : public TradutorException {
public:
    explicit ConfigurationException(const std::string& mensagem, int codigo = 5001);
};

/**
 * @brief Exceção específica para erros de conectividade/rede
 */
class NetworkException : public TradutorException {
public:
    explicit NetworkException(const std::string& mensagem, int codigo = 6001);
};

/**
 * @brief Exceção específica para erros de API (códigos de resposta HTTP)
 */
class APIException : public TradutorException {
private:
    int _codigoHTTP;                           ///< Código de resposta HTTP
    
public:
    /**
     * @brief Construtor com código HTTP
     * @param mensagem Mensagem de erro
     * @param codigoHTTP Código de resposta HTTP
     * @param codigo Código interno do erro
     */
    APIException(const std::string& mensagem, int codigoHTTP, int codigo = 7001);
    
    /**
     * @brief Obtém o código de resposta HTTP
     * @return Código HTTP da resposta
     */
    int obterCodigoHTTP() const noexcept;
};
