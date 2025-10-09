// Pipeline: captura (BlackHole) -> STT (en) -> tradução (en->pt) -> TTS

#include "../design/AudioListener.h"
#include "../design/HttpClient.h"
#include "../design/WavEncoder.h"
#include "../design/TextToSpeech.h"
#include "../design/Exceptions.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <atomic>
#include <cmath>
#include <algorithm>

using json = nlohmann::json;

// Configurações
constexpr int SAMPLE_RATE = 16000;
constexpr int CHANNELS = 1;
constexpr int FRAMES_PER_BUFFER = 960;
constexpr float BATCH_DURATION = 3.0f;

// URLs dos serviços
constexpr const char* STT_URL_PT = "http://localhost:8765/stt?lang=pt";
constexpr const char* STT_URL_EN = "http://localhost:8765/stt?lang=en";
constexpr const char* STT_HEALTH = "http://localhost:8765/health";
constexpr const char* TRANSLATE_URL = "http://localhost:8766/translate";
constexpr const char* TRANSLATE_HEALTH = "http://localhost:8766/health";

// Estado global
std::atomic<bool> running{true};
std::atomic<int> transcriptionCount{0};
std::string currentDirection = "en-pt";  // en-pt (inglês→português) por padrão

// Calcular RMS
float calculateRMS(const std::vector<float>& samples) {
    if (samples.empty()) return 0.0f;
    double sumSquares = 0.0;
    for (float sample : samples) {
        sumSquares += sample * sample;
    }
    return std::sqrt(sumSquares / samples.size());
}

// Converter RMS para dB
float rmsToDb(float rms) {
    if (rms <= 0.0f) return -96.0f;
    return 20.0f * std::log10(rms);
}

// Verificar servidores
bool checkServers() {
    std::cout << "Verificando servidores...\n\n";
    
    // STT
    std::cout << "Servidor STT (porta 8765):\n";
    try {
        HttpClient client;
        auto response = client.get(STT_HEALTH);
        
        if (response.codigoStatus == 200) {
            json healthData = json::parse(response.corpo);
            std::cout << "   Status: " << healthData["status"].get<std::string>() << "\n";
            std::cout << "   Model: " << healthData["model"].get<std::string>() << "\n";
        } else {
            std::cerr << "   ❌ Servidor STT não respondeu corretamente\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cerr << "   ❌ Erro: " << e.what() << "\n";
        std::cerr << "   Inicie: python3 scripts/stt_server.py\n";
        return false;
    }
    
    // Tradução
    std::cout << "\nServidor de Tradução (porta 8766):\n";
    try {
        HttpClient client;
        auto response = client.get(TRANSLATE_HEALTH);
        
        if (response.codigoStatus == 200) {
            json healthData = json::parse(response.corpo);
            std::cout << "   Status: " << healthData["status"].get<std::string>() << "\n";
            std::cout << "   Service: " << healthData["service"].get<std::string>() << "\n";
        } else {
            std::cerr << "   ❌ Servidor de tradução não respondeu corretamente\n";
            return false;
        }
    } catch (const std::exception& e) {
        std::cerr << "   ❌ Erro: " << e.what() << "\n";
        std::cerr << "   Inicie: python3 scripts/translation_server.py\n";
        return false;
    }
    
    std::cout << "\nServidores online.\n\n";
    return true;
}

// Transcrever áudio
std::string transcribeAudio(const std::vector<float>& audioSamples, const std::string& language) {
    try {
        // Converter para WAV
        std::vector<uint8_t> wavData = WavEncoder::floatToWav(audioSamples, SAMPLE_RATE, CHANNELS);
        std::string audioB64 = WavEncoder::base64Encode(wavData);
        
        // Criar JSON request
        json requestData;
        requestData["audio"] = audioB64;
        requestData["sample_rate"] = SAMPLE_RATE;
        
        // Enviar para STT
        HttpClient client;
        client.setTimeout(30);
        
        std::map<std::string, std::string> headers;
        headers["Content-Type"] = "application/json";
        
        const char* url = (language == "pt") ? STT_URL_PT : STT_URL_EN;
        auto response = client.post(url, requestData.dump(), headers);
        
        if (response.codigoStatus == 200) {
            json result = json::parse(response.corpo);
            return result["text"].get<std::string>();
        }
        
    } catch (const std::exception& e) {
        std::cerr << "   ❌ Erro no STT: " << e.what() << "\n";
    }
    
    return "";
}

// Traduzir texto
std::string translateText(const std::string& text, const std::string& from, const std::string& to) {
    try {
        std::string url = std::string(TRANSLATE_URL) + "?from=" + from + "&to=" + to;
        
        json requestData;
        requestData["text"] = text;
        
        HttpClient client;
        client.setTimeout(10);
        
        std::map<std::string, std::string> headers;
        headers["Content-Type"] = "application/json";
        
        auto response = client.post(url, requestData.dump(), headers);
        
        if (response.codigoStatus == 200) {
            json result = json::parse(response.corpo);
            return result["translated"].get<std::string>();
        }
        
    } catch (const std::exception& e) {
        std::cerr << "   ❌ Erro na tradução: " << e.what() << "\n";
    }
    
    return "";
}

// Processar áudio completo
void processAudio(const std::vector<float>& audioSamples, AudioListener& listener) {
    transcriptionCount++;
    
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "🎤 Pipeline #" << transcriptionCount << " - " 
              << ((currentDirection == "en-pt") ? "English → Português" : "Português → Inglês") 
              << "\n";
    std::cout << std::string(80, '=') << "\n";
    
    auto totalStart = std::chrono::high_resolution_clock::now();
    
    // 1. STT
    std::string sourceLang = (currentDirection == "en-pt") ? "en" : "pt";
    std::string targetLang = (currentDirection == "en-pt") ? "pt" : "en";
    
    std::cout << "\nSTT (lang=" << sourceLang << ")\n";
    
    auto sttStart = std::chrono::high_resolution_clock::now();
    std::string transcription = transcribeAudio(audioSamples, sourceLang);
    auto sttEnd = std::chrono::high_resolution_clock::now();
    auto sttTime = std::chrono::duration_cast<std::chrono::milliseconds>(sttEnd - sttStart);
    
    if (transcription.empty()) {
        std::cout << "   Nenhuma fala detectada\n";
        return;
    }
    
    std::cout << "   Texto: \"" << transcription << "\"\n";
    std::cout << "   Tempo STT: " << sttTime.count() << " ms\n";
    
    // 2. Tradução
    std::cout << "\nTradução (" << sourceLang << "->" << targetLang << ")\n";
    
    auto transStart = std::chrono::high_resolution_clock::now();
    std::string translation = translateText(transcription, sourceLang, targetLang);
    auto transEnd = std::chrono::high_resolution_clock::now();
    auto transTime = std::chrono::duration_cast<std::chrono::milliseconds>(transEnd - transStart);
    
    if (translation.empty()) {
        std::cout << "   Erro na tradução\n";
        return;
    }
    
    std::cout << "   Texto: \"" << translation << "\"\n";
    std::cout << "   Tempo Tradução: " << transTime.count() << " ms\n";
    
    // 3. TTS (Text-to-Speech)
    std::cout << "\nTTS (lang=" << targetLang << ")\n";
    
    try {
        TextToSpeech tts("");
        tts.setIdioma(targetLang);
        tts.setVelocidade(1.2f);
        tts.setAudioDeviceId(91);
        
        auto ttsStart = std::chrono::high_resolution_clock::now();
        tts.converterEReproduzir(translation);
        auto ttsEnd = std::chrono::high_resolution_clock::now();
        auto ttsTime = std::chrono::duration_cast<std::chrono::milliseconds>(ttsEnd - ttsStart);
        
        std::cout << "   Tempo TTS: " << ttsTime.count() << " ms\n";
        
        // 4. Resultado Final
        auto totalEnd = std::chrono::high_resolution_clock::now();
        auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(totalEnd - totalStart);
        
        std::cout << "\nResultado:\n";
        std::cout << "+" << std::string(78, '-') << "+\n";
        std::cout << "| 🗣️  Original (" << sourceLang << "): " 
                  << std::setw(59) << std::left << transcription.substr(0, 59) << " |\n";
        std::cout << "| 🌍 Traduzido (" << targetLang << "): " 
                  << std::setw(58) << std::left << translation.substr(0, 58) << " |\n";
        std::cout << "+" << std::string(78, '-') << "+\n";
        
        std::cout << "\nTempos:\n";
        std::cout << "   STT: " << sttTime.count() << " ms\n";
        std::cout << "   TRAD: " << transTime.count() << " ms\n";
        std::cout << "   TTS: " << ttsTime.count() << " ms\n";
        std::cout << "   TOTAL: " << totalTime.count() << " ms\n";
        
        // Análise de latência
        auto latencySemTTS = totalTime.count() - ttsTime.count();
        if (latencySemTTS < 1500) {
            std::cout << "\nLatência (sem TTS) < 1.5s\n";
        } else if (latencySemTTS < 2000) {
            std::cout << "\nLatência (sem TTS) < 2.0s\n";
        } else {
            std::cout << "\nLatência alta (> 2.0s)\n";
        }
        
    } catch (const TTSException& e) {
        std::cerr << "   ❌ Erro no TTS: " << e.what() << "\n";
        std::cout << "   Mostrando apenas texto (sem áudio)\n";
        
        (void)listener;
        
        // Mostrar resultado mesmo sem TTS
        auto totalEnd = std::chrono::high_resolution_clock::now();
        auto totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(totalEnd - totalStart);
        
        std::cout << "\nResultado:\n";
        std::cout << "+" << std::string(78, '-') << "+\n";
        std::cout << "| 🗣️  Original (" << sourceLang << "): " 
                  << std::setw(59) << std::left << transcription.substr(0, 59) << " |\n";
        std::cout << "| 🌍 Traduzido (" << targetLang << "): " 
                  << std::setw(58) << std::left << translation.substr(0, 58) << " |\n";
        std::cout << "+" << std::string(78, '-') << "+\n";
    }
    
    std::cout << std::string(80, '=') << "\n";
}

int main() {
    std::cout << "Pipeline: Captura + STT + Tradução + TTS\n\n";
    
    // 1. Verificar servidores
    if (!checkServers()) {
        return 1;
    }
    
    // 2. Verificar BlackHole
    std::cout << "Verificando BlackHole...\n";
    if (!AudioListener::dispositivoExiste("BlackHole")) {
        std::cerr << "❌ BlackHole não encontrado!\n";
        std::cerr << AudioListener::listarDispositivos() << std::endl;
        return 1;
    }
    std::cout << "BlackHole encontrado.\n\n";
    
    // 3. Criar AudioListener
    std::cout << "Criando AudioListener...\n";
    AudioListener listener(SAMPLE_RATE, CHANNELS, FRAMES_PER_BUFFER);
    
    try {
        listener.iniciarCaptura();
    } catch (const AudioException& e) {
        std::cerr << "❌ Erro ao iniciar captura: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "Captura iniciada.\n\n";
    
    // 4. Loop principal
    std::cout << "Batch: " << BATCH_DURATION << "s | Direção: en->pt\n";
    
    std::vector<float> batch;
    size_t samplesPerBatch = static_cast<size_t>(SAMPLE_RATE * BATCH_DURATION);
    batch.reserve(samplesPerBatch * 2);
    
    int batchCount = 0;
    
    try {
        while (running) {
            // Ler áudio do ring buffer
            std::vector<float> audio = listener.obterAudio();
            
            if (!audio.empty()) {
                batch.insert(batch.end(), audio.begin(), audio.end());
                
                // Mostrar progresso
                float progress = (batch.size() * 100.0f) / samplesPerBatch;
                if (progress < 100.0f) {
                    std::cout << "\r   📊 Coletando: " << std::fixed << std::setprecision(1) 
                              << progress << "% (" << batch.size() << "/" << samplesPerBatch << ")   ";
                    std::cout << std::flush;
                }
            }
            
            // Quando batch estiver completo, processar
            if (batch.size() >= samplesPerBatch) {
                batchCount++;
                
                float rms = calculateRMS(batch);
                float db = rmsToDb(rms);
                
                std::cout << "\rBatch completo | RMS: " << std::fixed << std::setprecision(4) 
                          << rms << " (" << std::setprecision(1) << db << " dB)          \n";
                
                // Só processar se tiver áudio
                if (rms > 0.001f) {
                    processAudio(batch, listener);
                } else {
                    std::cout << "   Nível de áudio muito baixo\n";
                }
                
                batch.clear();
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Erro: " << e.what() << "\n";
    }
    
    // Cleanup
    std::cout << "\n\nParando captura...\n";
    listener.pararCaptura();
    
    std::cout << "\n📊 Estatísticas:\n";
    std::cout << "   Batches processados: " << batchCount << "\n";
    std::cout << "   Traduções realizadas: " << transcriptionCount.load() << "\n";
    std::cout << "\n✅ Demo concluído!\n";
    
    return 0;
}

