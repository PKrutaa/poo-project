#pragma once

#include <string>
#include <vector>
#include <memory>

/**
 * @brief Enumeração para tipos de voz disponíveis
 */
enum class TipoVoz {
    MASCULINA,
    FEMININA,
    INFANTIL,
    ROBOTICA
};

/**
 * @brief Classe responsável por converter texto em áudio sintetizado
 * 
 * Esta classe implementa a funcionalidade de Text-to-Speech usando
 * APIs externas para gerar áudio a partir de texto traduzido.
 */
class TextToSpeech {
private:
    std::string _apiKey;                        ///< Chave da API de TTS
    TipoVoz _tipoVoz;                          ///< Tipo de voz selecionado
    float _velocidade;                          ///< Velocidade da fala (0.5 a 2.0)
    std::string _idioma;                        ///< Idioma para síntese
    std::unique_ptr<class HttpClient> _httpClient; ///< Cliente HTTP para APIs
    void* _dispositivoSaida;                   ///< Dispositivo de saída de áudio direto
    
    /**
     * @brief Realiza chamada para API de Text-to-Speech
     * @param texto Texto a ser convertido em áudio
     * @return Dados de áudio em formato binário
     */
    std::vector<uint8_t> chamarAPITTS(const std::string& texto);
    
    /**
     * @brief Valida se o texto é adequado para síntese
     * @param texto Texto para validar
     * @return true se texto é válido
     */
    bool validarTexto(const std::string& texto) const;
    
    /**
     * @brief Converte dados binários da API para formato float
     * @param dadosBinarios Dados de áudio da API
     * @return Vector com dados em formato float
     */
    std::vector<float> converterParaFloat(const std::vector<uint8_t>& dadosBinarios) const;
    
    /**
     * @brief Converte enum TipoVoz para string usada pela API
     * @param tipo Tipo de voz
     * @return String correspondente para a API
     */
    std::string tipoVozParaString(TipoVoz tipo) const;
    
    /**
     * @brief Configura dispositivo de saída de áudio
     * @return true se configuração foi bem-sucedida
     */
    bool configurarDispositivoSaida();

public:
    /**
     * @brief Construtor com chave de API
     * @param apiKey Chave da API de Text-to-Speech
     */
    explicit TextToSpeech(const std::string& apiKey);
    
    /**
     * @brief Construtor com parâmetros personalizados
     * @param apiKey Chave da API
     * @param idioma Idioma para síntese
     * @param tipoVoz Tipo de voz inicial
     */
    TextToSpeech(const std::string& apiKey, const std::string& idioma, TipoVoz tipoVoz);
    
    /**
     * @brief Destrutor virtual
     */
    virtual ~TextToSpeech();
    
    /**
     * @brief Converte texto em áudio sintetizado e reproduz imediatamente
     * @param texto Texto a ser convertido em fala
     * @throws TTSException se houver erro na conversão ou reprodução
     */
    void converterEReproduzir(const std::string& texto);
    
    /**
     * @brief Converte texto em áudio sintetizado (sem reproduzir)
     * @param texto Texto a ser convertido em fala
     * @return Vector com dados de áudio em formato float
     * @throws TTSException se houver erro na conversão
     */
    std::vector<float> converter(const std::string& texto);
    
    /**
     * @brief Define o tipo de voz para síntese
     * @param tipo Tipo de voz desejado
     */
    void setTipoVoz(TipoVoz tipo);
    
    /**
     * @brief Define a velocidade da fala
     * @param velocidade Velocidade (0.5 = lenta, 1.0 = normal, 2.0 = rápida)
     */
    void setVelocidade(float velocidade);
    
    /**
     * @brief Define o volume da fala
     * @param volume Volume (0.0 = mudo, 1.0 = máximo)
     */
    void setVolume(float volume);
    
    /**
     * @brief Define o idioma para síntese
     * @param idioma Código do idioma (ex: "pt-BR", "en-US")
     */
    void setIdioma(const std::string& idioma);
    
    /**
     * @brief Obtém o tipo de voz atual
     * @return Tipo de voz selecionado
     */
    TipoVoz getTipoVoz() const;
    
    /**
     * @brief Obtém a velocidade atual da fala
     * @return Velocidade da fala
     */
    float getVelocidade() const;
    
    
    /**
     * @brief Obtém o idioma atual para síntese
     * @return Código do idioma
     */
    std::string getIdioma() const;
    
    /**
     * @brief Verifica se a API está disponível e funcionando
     * @return true se API está acessível
     */
    bool testarConexaoAPI() const;
    
    /**
     * @brief Obtém lista de vozes disponíveis para um idioma
     * @param idioma Código do idioma
     * @return Vector com tipos de voz disponíveis
     */
    std::vector<TipoVoz> obterVozesDisponiveis(const std::string& idioma) const;
    
    /**
     * @brief Reproduz áudio diretamente no dispositivo de saída
     * @param audioSintetizado Dados de áudio para reprodução imediata
     * @return true se reprodução foi bem-sucedida
     */
    bool reproduzirAudioDireto(const std::vector<float>& audioSintetizado);
};
