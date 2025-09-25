#pragma once

#include <vector>
#include <memory>
#include <functional>

/**
 * @brief Classe responsável por capturar áudio do microfone em tempo real
 * 
 * Esta classe implementa a funcionalidade de captura de áudio usando
 * a biblioteca PortAudio, seguindo o padrão Observer para notificar
 * quando novos dados de áudio estão disponíveis.
 */
class AudioListener {
private:
    void* _dispositivoAudio;                    ///< Ponteiro para o dispositivo de áudio
    bool _estaCapturando;                       ///< Flag indicando se está capturando
    std::vector<float> _bufferAudio;            ///< Buffer para dados de áudio
    int _taxaAmostragem;                        ///< Taxa de amostragem em Hz
    int _canais;                                ///< Número de canais de áudio
    int _tamanhoBuffer;                         ///< Tamanho do buffer em samples
    
    std::function<void(const std::vector<float>&)> _callback; ///< Callback para novos dados

    /**
     * @brief Configura o dispositivo de áudio padrão
     * @return true se configuração foi bem-sucedida
     */
    bool configurarDispositivo();
    
    /**
     * @brief Callback interno chamado quando dados de áudio chegam
     * @param dados Ponteiro para os dados de áudio
     * @param tamanho Número de samples
     */
    void callbackAudioInterno(const float* dados, int tamanho);

public:
    /**
     * @brief Construtor padrão
     * Inicializa com configurações padrão: 44100Hz, mono, buffer de 1024 samples
     */
    AudioListener();
    
    /**
     * @brief Construtor com parâmetros personalizados
     * @param taxaAmostragem Taxa de amostragem em Hz
     * @param canais Número de canais (1=mono, 2=estéreo)
     * @param tamanhoBuffer Tamanho do buffer em samples
     */
    AudioListener(int taxaAmostragem, int canais, int tamanhoBuffer);
    
    /**
     * @brief Destrutor virtual
     */
    virtual ~AudioListener();
    
    /**
     * @brief Inicia a captura de áudio do microfone
     * @return true se iniciou com sucesso, false caso contrário
     * @throws AudioException se houver erro na inicialização
     */
    bool iniciarCaptura();
    
    /**
     * @brief Para a captura de áudio
     */
    void pararCaptura();
    
    /**
     * @brief Retorna o áudio capturado mais recente
     * @return Vector com dados de áudio em formato float (-1.0 a 1.0)
     */
    std::vector<float> obterAudio() const;
    
    /**
     * @brief Verifica se está atualmente capturando áudio
     * @return true se está capturando, false caso contrário
     */
    bool estaCapturando() const;
    
    /**
     * @brief Define callback para ser chamado quando novos dados chegarem
     * @param callback Função a ser chamada com os novos dados
     */
    void setCallback(std::function<void(const std::vector<float>&)> callback);
    
    /**
     * @brief Obtém a taxa de amostragem atual
     * @return Taxa de amostragem em Hz
     */
    int getTaxaAmostragem() const;
    
    /**
     * @brief Obtém o número de canais
     * @return Número de canais
     */
    int getCanais() const;
};
