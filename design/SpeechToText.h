#pragma once

#include <string>
#include <vector>
#include <memory>

/**
 * @brief Classe responsável por converter áudio em texto usando APIs de STT
 * 
 * Esta classe abstrai a funcionalidade de Speech-to-Text, permitindo
 * diferentes implementações de APIs (Google Speech, Microsoft, etc.)
 */
class SpeechToText {
private:
    std::string _apiKey;                        ///< Chave da API de STT
    std::string _idioma;                        ///< Idioma para reconhecimento
    double _confiabilidadeMinima;               ///< Confiabilidade mínima aceitável
    double _ultimaConfiabilidade;               ///< Última confiabilidade obtida
    std::unique_ptr<class HttpClient> _httpClient; ///< Cliente HTTP para APIs
    
    /**
     * @brief Realiza chamada para API de Speech-to-Text
     * @param audio Dados de áudio para converter
     * @return Resposta JSON da API
     */
    std::string chamarAPISTT(const std::vector<float>& audio);
    
    /**
     * @brief Valida se os dados de áudio são válidos para processamento
     * @param audio Dados de áudio para validar
     * @return true se áudio é válido
     */
    bool validarAudio(const std::vector<float>& audio) const;
    
    /**
     * @brief Converte dados de áudio float para formato aceito pela API
     * @param audio Dados em formato float
     * @return Dados em formato apropriado (base64, wav, etc.)
     */
    std::string formatarAudioParaAPI(const std::vector<float>& audio) const;
    
    /**
     * @brief Processa resposta JSON da API e extrai texto
     * @param respostaJSON Resposta da API em formato JSON
     * @return Texto reconhecido
     */
    std::string extrairTextoResposta(const std::string& respostaJSON);

public:
    /**
     * @brief Construtor com chave de API
     * @param apiKey Chave da API de Speech-to-Text
     */
    explicit SpeechToText(const std::string& apiKey);
    
    /**
     * @brief Destrutor virtual
     */
    virtual ~SpeechToText();
    
    /**
     * @brief Converte áudio capturado em texto
     * @param audio Vector com dados de áudio em formato float
     * @return Texto reconhecido a partir do áudio
     * @throws STTException se houver erro na conversão
     */
    std::string converter(const std::vector<float>& audio);
    
    /**
     * @brief Define o idioma para reconhecimento de fala
     * @param idioma Código do idioma (ex: "pt-BR", "en-US")
     */
    void setIdioma(const std::string& idioma);
    
    /**
     * @brief Obtém o idioma atual para reconhecimento
     * @return Código do idioma atual
     */
    std::string getIdioma() const;
    
    /**
     * @brief Define a confiabilidade mínima aceitável
     * @param confiabilidade Valor entre 0.0 e 1.0
     */
    void setConfiabilidadeMinima(double confiabilidade);
    
    /**
     * @brief Obtém a confiabilidade da última conversão realizada
     * @return Valor de confiabilidade entre 0.0 e 1.0
     */
    double obterUltimaConfiabilidade() const;
    
    /**
     * @brief Verifica se a API está disponível e funcionando
     * @return true se API está acessível
     */
    bool testarConexaoAPI() const;
};
