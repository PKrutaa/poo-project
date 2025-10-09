#include "../design/WavEncoder.h"
#include <algorithm>
#include <cstring>
#include <cmath>

// Tabela para base64
static const char base64_chars[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

std::vector<int16_t> WavEncoder::floatToPCM16(const std::vector<float>& floatSamples) {
    std::vector<int16_t> pcm16(floatSamples.size());
    
    for (size_t i = 0; i < floatSamples.size(); i++) {
        // Clampar entre -1.0 e 1.0
        float sample = std::max(-1.0f, std::min(1.0f, floatSamples[i]));
        
        // Converter para int16 (-32768 a 32767)
        if (sample >= 0.0f) {
            pcm16[i] = static_cast<int16_t>(sample * 32767.0f);
        } else {
            pcm16[i] = static_cast<int16_t>(sample * 32768.0f);
        }
    }
    
    return pcm16;
}

WavEncoder::WavHeader WavEncoder::createHeader(uint32_t dataSize, int sampleRate, 
                                               int channels, int bitsPerSample) {
    WavHeader header;
    
    // RIFF chunk
    std::memcpy(header.riff, "RIFF", 4);
    header.fileSize = 36 + dataSize;  // Header (44 bytes) - 8 + data
    std::memcpy(header.wave, "WAVE", 4);
    
    // fmt chunk
    std::memcpy(header.fmt, "fmt ", 4);
    header.fmtSize = 16;  // PCM
    header.audioFormat = 1;  // PCM
    header.numChannels = channels;
    header.sampleRate = sampleRate;
    header.bitsPerSample = bitsPerSample;
    header.blockAlign = channels * bitsPerSample / 8;
    header.byteRate = sampleRate * header.blockAlign;
    
    // data chunk
    std::memcpy(header.data, "data", 4);
    header.dataSize = dataSize;
    
    return header;
}

std::vector<uint8_t> WavEncoder::createWav(const std::vector<int16_t>& pcm16Samples,
                                           int sampleRate, int channels) {
    uint32_t dataSize = pcm16Samples.size() * sizeof(int16_t);
    WavHeader header = createHeader(dataSize, sampleRate, channels, 16);
    
    // Criar buffer com header + dados
    std::vector<uint8_t> wavData;
    wavData.reserve(sizeof(WavHeader) + dataSize);
    
    // Copiar header
    const uint8_t* headerBytes = reinterpret_cast<const uint8_t*>(&header);
    wavData.insert(wavData.end(), headerBytes, headerBytes + sizeof(WavHeader));
    
    // Copiar dados PCM16
    const uint8_t* pcmBytes = reinterpret_cast<const uint8_t*>(pcm16Samples.data());
    wavData.insert(wavData.end(), pcmBytes, pcmBytes + dataSize);
    
    return wavData;
}

std::vector<uint8_t> WavEncoder::floatToWav(const std::vector<float>& floatSamples,
                                            int sampleRate, int channels) {
    std::vector<int16_t> pcm16 = floatToPCM16(floatSamples);
    return createWav(pcm16, sampleRate, channels);
}

std::string WavEncoder::base64Encode(const std::vector<uint8_t>& data) {
    std::string encoded;
    int val = 0;
    int valb = -6;
    
    for (uint8_t c : data) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            encoded.push_back(base64_chars[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    
    if (valb > -6) {
        encoded.push_back(base64_chars[((val << 8) >> (valb + 8)) & 0x3F]);
    }
    
    while (encoded.size() % 4) {
        encoded.push_back('=');
    }
    
    return encoded;
}

std::vector<uint8_t> WavEncoder::base64Decode(const std::string& base64) {
    std::vector<uint8_t> decoded;
    std::vector<int> T(256, -1);
    
    for (int i = 0; i < 64; i++) {
        T[base64_chars[i]] = i;
    }
    
    int val = 0;
    int valb = -8;
    
    for (char c : base64) {
        if (T[c] == -1) break;
        val = (val << 6) + T[c];
        valb += 6;
        if (valb >= 0) {
            decoded.push_back((val >> valb) & 0xFF);
            valb -= 8;
        }
    }
    
    return decoded;
}

