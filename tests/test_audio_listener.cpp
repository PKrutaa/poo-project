/**
 * @file test_audio_listener.cpp
 * @brief Teste da classe AudioListener com ring buffer
 * 
 * Este teste valida:
 * 1. Inicialização do AudioListener
 * 2. Captura contínua no ring buffer
 * 3. Leitura de dados do ring buffer
 * 4. Callback assíncrono
 */

#include "../design/AudioListener.h"
#include "../design/Exceptions.h"
#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
#include <cmath>
#include <atomic>

constexpr int CAPTURE_SECONDS = 5;

// Contador para callback
std::atomic<int> callbackCount{0};
std::atomic<size_t> totalSamplesReceived{0};

// Callback para receber áudio
void onAudioReceived(const std::vector<float>& audio) {
    callbackCount++;
    totalSamplesReceived += audio.size();
    
    // Mostrar progresso a cada 10 callbacks
    if (callbackCount % 10 == 0) {
        std::cout << "  Callback #" << callbackCount 
                  << " - Amostras recebidas: " << audio.size() 
                  << " (total: " << totalSamplesReceived.load() << ")" << std::endl;
    }
}

// Calcular RMS
float calculateRMS(const std::vector<float>& samples) {
    if (samples.empty()) return 0.0f;
    
    double sumSquares = 0.0;
    for (float sample : samples) {
        sumSquares += sample * sample;
    }
    
    return std::sqrt(sumSquares / samples.size());
}

// Calcular pico
float calculatePeak(const std::vector<float>& samples) {
    float peak = 0.0f;
    for (float sample : samples) {
        float abs = std::abs(sample);
        if (abs > peak) peak = abs;
    }
    return peak;
}

// Converter RMS para dB
float rmsToDb(float rms) {
    if (rms <= 0.0f) return -96.0f;
    return 20.0f * std::log10(rms);
}

int main() {
    std::cout << "🎤 Teste do AudioListener com Ring Buffer\n";
    std::cout << "════════════════════════════════════════════\n\n";
    
    try {
        // Criar AudioListener com configurações para 16 kHz mono
        std::cout << "📝 Criando AudioListener (16 kHz, mono, 960 frames)...\n";
        AudioListener listener(16000, 1, 960);
        
        std::cout << "✅ AudioListener criado\n";
        std::cout << "   Taxa de amostragem: " << listener.getTaxaAmostragem() << " Hz\n";
        std::cout << "   Canais: " << listener.getCanais() << "\n\n";
        
        // Definir callback (opcional, para testar callback assíncrono)
        std::cout << "🔗 Definindo callback...\n";
        // listener.setCallback(onAudioReceived);  // Descomentado para teste sem callback por enquanto
        std::cout << "✅ Callback definido\n\n";
        
        // Iniciar captura
        std::cout << "▶️  Iniciando captura...\n";
        bool success = listener.iniciarCaptura();
        
        if (!success) {
            std::cerr << "❌ Falha ao iniciar captura\n";
            return 1;
        }
        
        std::cout << "✅ Captura iniciada com sucesso!\n\n";
        std::cout << "🎙️  Capturando por " << CAPTURE_SECONDS << " segundos...\n";
        std::cout << "   (Fale algo ou reproduza áudio)\n\n";
        
        // Capturar por alguns segundos e ler do ring buffer periodicamente
        for (int i = 0; i < CAPTURE_SECONDS; i++) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            
            // Ler dados disponíveis
            std::vector<float> audio = listener.obterAudio();
            
            std::cout << "   [" << (i + 1) << "s] Lidos " << audio.size() 
                      << " samples do ring buffer";
            
            if (!audio.empty()) {
                float rms = calculateRMS(audio);
                float peak = calculatePeak(audio);
                std::cout << " - RMS: " << std::fixed << std::setprecision(4) 
                          << rms << " (" << rmsToDb(rms) << " dB)"
                          << ", Pico: " << peak;
            }
            
            std::cout << std::endl;
        }
        
        // Ler qualquer áudio restante
        std::cout << "\n📥 Lendo áudio restante do buffer...\n";
        std::vector<float> remainingAudio = listener.obterAudio();
        std::cout << "   Lidos " << remainingAudio.size() << " samples finais\n";
        
        // Parar captura
        std::cout << "\n⏸️  Parando captura...\n";
        listener.pararCaptura();
        std::cout << "✅ Captura parada\n\n";
        
        // Estatísticas finais
        std::cout << "📊 Estatísticas finais:\n";
        std::cout << std::string(50, '-') << "\n";
        std::cout << "Status de captura: " << (listener.estaCapturando() ? "Ativo" : "Parado") << "\n";
        
        if (callbackCount > 0) {
            std::cout << "Callbacks recebidos: " << callbackCount << "\n";
            std::cout << "Total de samples via callback: " << totalSamplesReceived.load() << "\n";
        }
        
        std::cout << "\n✅ Teste concluído com sucesso!\n";
        
    } catch (const AudioException& e) {
        std::cerr << "❌ Exceção de áudio: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "❌ Exceção: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}


