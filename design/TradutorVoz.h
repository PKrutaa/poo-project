#pragma once

#include "AudioListener.h"
#include "SpeechToText.h"
#include "Translator.h"
#include "TextToSpeech.h"
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <ctime>

/**
 * @brief Estrutura para armazenar configurações do sistema
 */
struct ConfiguracaoSistema {
    std::string idiomaOrigem = "pt-BR";         ///< Idioma de origem padrão
    std::string idiomaDestino = "en-US";       ///< Idioma de destino padrão
    double confiabilidadeMinima = 0.7;         ///< Confiabilidade mínima STT
    float duracaoBatch = 3.0f;                 ///< Duração de cada batch em segundos
    bool salvarHistorico = true;               ///< Se deve salvar histórico
    int maxHistorico = 50;                     ///< Máximo de entradas no histórico
    bool modoVerboso = false;                  ///< Exibir logs detalhados
    float velocidadeFala = 1.0f;              ///< Velocidade da fala (0.5 a 2.0)
    float volumeAudio = 1.0f;                 ///< Volume (0.0 a 1.0)
};

/**
 * @brief Estrutura para entrada do histórico de traduções
 */
struct EntradaHistorico {
    std::string textoOriginal;                 ///< Texto original reconhecido
    std::string textoTraduzido;                ///< Texto após tradução
    std::string idiomaOrigem;                  ///< Idioma do texto original
    std::string idiomaDestino;                 ///< Idioma da tradução
    double confiabilidade;                     ///< Confiabilidade do STT
    time_t timestamp;                          ///< Momento da tradução
};

/**
 * @brief Classe principal que coordena todo o processo de tradução de voz em tempo real
 * 
 * Esta classe orquestra a captura contínua de áudio, processamento em batches
 * e tradução em tempo real. O áudio é capturado continuamente, processado
 * em chunks de alguns segundos, e o resultado é reproduzido imediatamente.
 */
class TradutorVoz {
private:
    std::unique_ptr<AudioListener> _audioListener;     ///< Componente de captura de áudio
    std::unique_ptr<SpeechToText> _speechToText;       ///< Componente STT
    std::unique_ptr<Translator> _translator;           ///< Componente de tradução
    std::unique_ptr<TextToSpeech> _textToSpeech;       ///< Componente TTS
    
    ConfiguracaoSistema _configuracao;                 ///< Configurações do sistema
    std::vector<EntradaHistorico> _historico;          ///< Histórico de traduções
    
    std::atomic<bool> _sistemaInicializado;            ///< Flag de inicialização
    std::atomic<bool> _traducaoAtiva;                  ///< Flag indicando se tradução está ativa
    
    std::thread _threadProcessamento;                  ///< Thread para processamento em tempo real
    std::vector<float> _batchAtual;                    ///< Batch atual de áudio sendo coletado
    std::mutex _mutexBatch;                            ///< Mutex para acesso ao batch
    std::mutex _mutexHistorico;                        ///< Mutex para histórico
    
    /**
     * @brief Valida se todas as configurações são válidas
     * @return true se configuração é válida
     */
    bool validarConfiguracao() const;
    
    /**
     * @brief Salva uma nova entrada no histórico
     * @param original Texto original
     * @param traduzido Texto traduzido
     * @param confiabilidade Confiabilidade da conversão STT
     */
    void salvarHistorico(const std::string& original, const std::string& traduzido, 
                        double confiabilidade);
    
    /**
     * @brief Callback chamado quando novo áudio é capturado (em tempo real)
     * @param audio Dados de áudio capturados
     */
    void onNovoAudioCapturado(const std::vector<float>& audio);
    
    /**
     * @brief Processa um batch completo de áudio em tempo real
     * Executa STT → Tradução → TTS → Reprodução
     */
    void processarBatchAudio();
    
    /**
     * @brief Thread principal que roda o loop de processamento contínuo
     */
    void loopProcessamentoContinuo();
    
    /**
     * @brief Reproduz áudio sintetizado diretamente
     * @param audioSintetizado Dados de áudio para reprodução
     */
    void reproduzirAudioTraduzido(const std::vector<float>& audioSintetizado);

public:
    /**
     * @brief Construtor padrão
     */
    TradutorVoz();
    
    /**
     * @brief Construtor com configuração personalizada
     * @param config Configurações iniciais do sistema
     */
    explicit TradutorVoz(const ConfiguracaoSistema& config);
    
    /**
     * @brief Destrutor
     */
    ~TradutorVoz();
    
    /**
     * @brief Inicializa todos os componentes do sistema
     * @return true se inicialização foi bem-sucedida
     * @throws ConfigurationException se houver erro na inicialização
     */
    bool inicializar();
    
    /**
     * @brief Inicia o processo de tradução contínua em tempo real
     * Começa a capturar áudio e processar traduções automaticamente por batches
     * @throws std::runtime_error se sistema não foi inicializado
     */
    void iniciarTraducaoTempoReal();
    
    /**
     * @brief Para o processo de tradução em tempo real
     */
    void pararTraducaoTempoReal();
    
    /**
     * @brief Configura os idiomas de origem e destino
     * @param origem Código do idioma de origem
     * @param destino Código do idioma de destino
     */
    void configurarIdiomas(const std::string& origem, const std::string& destino);
    
    /**
     * @brief Inverte os idiomas de tradução
     */
    void inverterIdiomas();
    
    /**
     * @brief Obtém o histórico de traduções
     * @return Vector com entradas do histórico
     */
    std::vector<EntradaHistorico> obterHistorico() const;
    
    /**
     * @brief Limpa o histórico de traduções
     */
    void limparHistorico();
    
    /**
     * @brief Obtém as configurações atuais do sistema
     * @return Estrutura com configurações
     */
    ConfiguracaoSistema obterConfiguracoes() const;
    
    /**
     * @brief Atualiza as configurações do sistema
     * @param novaConfig Nova configuração
     * @return true se atualização foi bem-sucedida
     */
    bool atualizarConfiguracoes(const ConfiguracaoSistema& novaConfig);
    
    /**
     * @brief Verifica se o sistema está inicializado e pronto para uso
     * @return true se sistema está pronto
     */
    bool estaPronto() const;
    
    /**
     * @brief Verifica se a tradução está atualmente ativa
     * @return true se tradução está rodando
     */
    bool estaRodando() const;
    
    /**
     * @brief Obtém status detalhado de todos os componentes
     * @return String com status de cada componente
     */
    std::string obterStatusSistema() const;
    
    /**
     * @brief Testa conectividade com todas as APIs necessárias
     * @return true se todas as APIs estão acessíveis
     */
    bool testarConectividade() const;
    
    /**
     * @brief Define duração dos batches de processamento
     * @param duracao Duração em segundos (recomendado: 2-5 segundos)
     */
    void setDuracaoBatch(float duracao);
    
    /**
     * @brief Obtém duração atual dos batches
     * @return Duração em segundos
     */
    float getDuracaoBatch() const;

    /**
     * @brief Define a velocidade da fala (0.5 a 2.0)
     * @param velocidade Velocidade desejada
     */
    void setVelocidadeFala(float velocidade);

    /**
     * @brief Obtém a velocidade da fala atual
     * @return Velocidade (0.5 a 2.0)
     */
    float getVelocidadeFala() const;

    /**
     * @brief Define o volume do áudio (0.0 a 1.0)
     * @param volume Volume desejado
     */
    void setVolumeAudio(float volume);

    /**
     * @brief Obtém o volume do áudio atual
     * @return Volume (0.0 a 1.0)
     */
    float getVolumeAudio() const;
};
