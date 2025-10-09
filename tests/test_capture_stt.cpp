/**
 * @file test_capture_stt.cpp
 * @brief Demo de captura de áudio + transcrição em tempo real
 * 
 * Este programa:
 * 1. Captura áudio do sistema (BlackHole)
 * 2. A cada X segundos, envia para o STT
 * 3. Mostra a transcrição no terminal em tempo real
 * 
 * Requisitos:
 * - BlackHole instalado e configurado
 * - Servidor STT rodando: python3 scripts/stt_server.py
 */

#include "../design/AudioListener.h"
#include "../design/HttpClient.h"
#include "../design/WavEncoder.h"
#include "../design/Exceptions.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <atomic>
#include <cmath>

using json = nlohmann::json;

// Configurações
constexpr int SAMPLE_RATE = 16000;     // 16 kHz
constexpr int CHANNELS = 1;            // Mono
constexpr int FRAMES_PER_BUFFER = 960; // ~60ms
constexpr float BATCH_DURATION = 3.0f; // Segundos de áudio por batch
constexpr const char* STT_URL = "http://localhost:8765/stt?lang=en";  // Inglês por padrão
constexpr const char* HEALTH_URL = "http://localhost:8765/health";

// Estado global
std::atomic<bool> running{true};
std::atomic<int> transcriptionCount{0};

// Calcular RMS para mostrar nível de áudio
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

// Verificar se servidor STT está rodando
bool checkSTTServer() {
    try {
        HttpClient client;
        auto response = client.get(HEALTH_URL);
        
        if (response.codigoStatus == 200) {
            json healthData = json::parse(response.corpo);
            std::cout << "✅ Servidor STT respondeu:\n";
            std::cout << "   Service: " << healthData["service"].get<std::string>() << "\n";
            std::cout << "   Model: " << healthData["model"].get<std::string>() << "\n";
            std::cout << "   Device: " << healthData["device"].get<std::string>() << "\n";
            return true;
        }
    } catch (const std::exception& e) {
        std::cerr << "❌ Erro ao conectar no servidor STT: " << e.what() << "\n";
        std::cerr << "\n💡 Inicie o servidor STT primeiro:\n";
        std::cerr << "   cd /Users/Kruta/facul/POO/final-project\n";
        std::cerr << "   python3 -m venv venv\n";
        std::cerr << "   source venv/bin/activate\n";
        std::cerr << "   pip install -r scripts/requirements.txt\n";
        std::cerr << "   python3 scripts/stt_server.py\n";
        return false;
    }
    return false;
}

// Transcrever áudio
std::string transcribeAudio(const std::vector<float>& audioSamples) {
    try {
        // Converter para WAV
        std::vector<uint8_t> wavData = WavEncoder::floatToWav(audioSamples, SAMPLE_RATE, CHANNELS);
        
        // Converter para base64
        std::string audioB64 = WavEncoder::base64Encode(wavData);
        
        // Criar JSON request
        json requestData;
        requestData["audio"] = audioB64;
        requestData["sample_rate"] = SAMPLE_RATE;
        
        // Enviar para STT
        HttpClient client;
        client.setTimeout(30);  // 30 segundos timeout
        
        std::map<std::string, std::string> headers;
        headers["Content-Type"] = "application/json";
        
        auto response = client.post(STT_URL, requestData.dump(), headers);
        
        if (response.codigoStatus == 200) {
            json result = json::parse(response.corpo);
            
            std::string text = result["text"].get<std::string>();
            double confidence = result["confidence"].get<double>();
            
            if (!text.empty()) {
                transcriptionCount++;
                std::cout << "\n+" << std::string(70, '-') << "+\n";
                std::cout << "| 🎤 Transcrição #" << std::setw(3) << transcriptionCount 
                          << "                                               |\n";
                std::cout << "+" << std::string(70, '-') << "+\n";
                std::cout << "| " << std::setw(68) << std::left << text << " |\n";
                std::cout << "+" << std::string(70, '-') << "+\n";
                std::cout << "| Confiança: " << std::fixed << std::setprecision(1) 
                          << (confidence * 100.0) << "%";
                std::cout << std::string(54, ' ') << "|\n";
                std::cout << "+" << std::string(70, '-') << "+\n";
                std::cout << std::flush;
                
                return text;
            } else {
                std::cout << "   [Nenhuma fala detectada neste segmento]\n" << std::flush;
            }
        } else {
            std::cerr << "❌ Erro HTTP " << response.codigoStatus << ": " << response.corpo << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Erro na transcrição: " << e.what() << "\n";
    }
    
    return "";
}

int main() {
    std::cout << "🎤 Demo: Captura de Áudio + STT em Tempo Real\n";
    std::cout << "═══════════════════════════════════════════════════════════════\n\n";
    
    // 1. Verificar servidor STT
    std::cout << "🔍 Verificando servidor STT...\n";
    if (!checkSTTServer()) {
        return 1;
    }
    std::cout << "\n";
    
    // 2. Verificar BlackHole
    std::cout << "🔍 Verificando BlackHole...\n";
    if (!AudioListener::dispositivoExiste("BlackHole")) {
        std::cerr << "❌ BlackHole não encontrado!\n";
        std::cerr << AudioListener::listarDispositivos() << std::endl;
        return 1;
    }
    std::cout << "✅ BlackHole encontrado!\n\n";
    
    // 3. Criar AudioListener
    std::cout << "📝 Criando AudioListener...\n";
    AudioListener listener(SAMPLE_RATE, CHANNELS, FRAMES_PER_BUFFER);
    
    try {
        listener.iniciarCaptura();
    } catch (const AudioException& e) {
        std::cerr << "❌ Erro ao iniciar captura: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "✅ Captura iniciada!\n\n";
    
    // 4. Loop principal
    std::cout << "═══════════════════════════════════════════════════════════════\n";
    std::cout << "🎙️  CAPTURANDO ÁUDIO E TRANSCREVENDO...\n";
    std::cout << "═══════════════════════════════════════════════════════════════\n";
    std::cout << "   - Duração do batch: " << BATCH_DURATION << " segundos\n";
    std::cout << "   - Taxa de amostragem: " << SAMPLE_RATE << " Hz\n";
    std::cout << "   - Reproduza áudio no seu computador para testar\n";
    std::cout << "   - Ctrl+C para parar\n";
    std::cout << "═══════════════════════════════════════════════════════════════\n\n";
    
    std::vector<float> batch;
    size_t samplesPerBatch = static_cast<size_t>(SAMPLE_RATE * BATCH_DURATION);
    batch.reserve(samplesPerBatch * 2);  // Reserve extra
    
    auto lastTranscription = std::chrono::steady_clock::now();
    int batchCount = 0;
    
    try {
        while (running) {
            // Ler áudio do ring buffer
            std::vector<float> audio = listener.obterAudio();
            
            if (!audio.empty()) {
                // Adicionar ao batch
                batch.insert(batch.end(), audio.begin(), audio.end());
                
                // Mostrar progresso
                float progress = (batch.size() * 100.0f) / samplesPerBatch;
                if (progress < 100.0f) {
                    std::cout << "\r   📊 Coletando áudio: " << std::fixed << std::setprecision(1) 
                              << progress << "% (" << batch.size() << "/" << samplesPerBatch << " samples)   ";
                    std::cout << std::flush;
                }
            }
            
            // Quando batch estiver completo, transcrever
            if (batch.size() >= samplesPerBatch) {
                batchCount++;
                
                // Calcular RMS para ver se tem áudio
                float rms = calculateRMS(batch);
                float db = rmsToDb(rms);
                
                std::cout << "\r   ✅ Batch #" << batchCount << " completo! "
                          << "RMS: " << std::fixed << std::setprecision(4) << rms 
                          << " (" << std::setprecision(1) << db << " dB)          \n";
                
                // Só transcrever se tiver um nível mínimo de áudio
                if (rms > 0.001f) {  // ~-60 dB
                    std::cout << "   🔄 Transcrevendo...\n";
                    
                    auto start = std::chrono::steady_clock::now();
                    transcribeAudio(batch);
                    auto end = std::chrono::steady_clock::now();
                    
                    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
                    std::cout << "   ⏱️  Tempo de transcrição: " << duration.count() << " ms\n\n";
                } else {
                    std::cout << "   ⚠️  Nível de áudio muito baixo, pulando transcrição\n\n";
                }
                
                // Limpar batch para próxima iteração
                batch.clear();
                lastTranscription = std::chrono::steady_clock::now();
            }
            
            // Sleep curto para não sobrecarregar CPU
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Erro: " << e.what() << "\n";
    }
    
    // Cleanup
    std::cout << "\n\n⏸️  Parando captura...\n";
    listener.pararCaptura();
    
    std::cout << "\n📊 Estatísticas:\n";
    std::cout << "   - Batches processados: " << batchCount << "\n";
    std::cout << "   - Transcrições bem-sucedidas: " << transcriptionCount.load() << "\n";
    std::cout << "\n✅ Demo concluído!\n";
    
    return 0;
}

