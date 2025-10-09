#pragma once

#include <vector>
#include <string>
#include <cstdint>

/**
 * @brief Utilitários para codificação de áudio em formato WAV
 */
class WavEncoder {
public:
    /**
     * @brief Converte samples float32 (-1.0 a 1.0) para PCM16 (int16)
     * @param floatSamples Samples em formato float
     * @return Vector de samples em PCM16
     */
    static std::vector<int16_t> floatToPCM16(const std::vector<float>& floatSamples);
    
    /**
     * @brief Cria arquivo WAV em memória (bytes) a partir de samples PCM16
     * @param pcm16Samples Samples em formato PCM16
     * @param sampleRate Taxa de amostragem (Hz)
     * @param channels Número de canais (1=mono, 2=estéreo)
     * @return Vector de bytes representando o arquivo WAV
     */
    static std::vector<uint8_t> createWav(const std::vector<int16_t>& pcm16Samples,
                                          int sampleRate, int channels);
    
    /**
     * @brief Converte samples float32 diretamente para WAV
     * Combina floatToPCM16() e createWav()
     * @param floatSamples Samples em formato float
     * @param sampleRate Taxa de amostragem (Hz)
     * @param channels Número de canais
     * @return Vector de bytes representando o arquivo WAV
     */
    static std::vector<uint8_t> floatToWav(const std::vector<float>& floatSamples,
                                           int sampleRate, int channels);
    
    /**
     * @brief Codifica dados binários em base64
     * @param data Dados binários
     * @return String em base64
     */
    static std::string base64Encode(const std::vector<uint8_t>& data);
    
    /**
     * @brief Decodifica string base64 para dados binários
     * @param base64 String em base64
     * @return Dados binários
     */
    static std::vector<uint8_t> base64Decode(const std::string& base64);

private:
    // Estruturas do header WAV
    struct WavHeader {
        // RIFF chunk
        char riff[4];           // "RIFF"
        uint32_t fileSize;      // Tamanho do arquivo - 8
        char wave[4];           // "WAVE"
        
        // fmt chunk
        char fmt[4];            // "fmt "
        uint32_t fmtSize;       // 16 para PCM
        uint16_t audioFormat;   // 1 para PCM
        uint16_t numChannels;   // Número de canais
        uint32_t sampleRate;    // Taxa de amostragem
        uint32_t byteRate;      // sampleRate * numChannels * bitsPerSample/8
        uint16_t blockAlign;    // numChannels * bitsPerSample/8
        uint16_t bitsPerSample; // 16 para PCM16
        
        // data chunk
        char data[4];           // "data"
        uint32_t dataSize;      // Tamanho dos dados de áudio
    } __attribute__((packed));
    
    /**
     * @brief Cria header WAV
     * @param dataSize Tamanho dos dados de áudio em bytes
     * @param sampleRate Taxa de amostragem
     * @param channels Número de canais
     * @param bitsPerSample Bits por sample (16 para PCM16)
     * @return Header WAV preenchido
     */
    static WavHeader createHeader(uint32_t dataSize, int sampleRate, 
                                  int channels, int bitsPerSample);
};

