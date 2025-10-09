/**
 * @file test_tts_class.cpp
 * @brief Teste da classe TextToSpeech
 */

#include "../design/TextToSpeech.h"
#include "../design/Exceptions.h"
#include <iostream>
#include <chrono>

int main() {
    std::cout << "🔊 Teste da Classe TextToSpeech\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    try {
        // Criar instância
        std::cout << "📝 Criando TextToSpeech...\n";
        TextToSpeech tts("");  // MVP não precisa de API key
        
        // Verificar se say está disponível
        std::cout << "🔍 Testando disponibilidade do say...\n";
        if (!tts.testarConexaoAPI()) {
            std::cerr << "❌ Comando say não disponível!\n";
            return 1;
        }
        std::cout << "✅ say está disponível\n\n";
        
        // Teste 1: Português normal
        std::cout << "Teste #1: Português (velocidade normal)\n";
        tts.setIdioma("pt-BR");
        tts.setVelocidade(1.0f);
        std::cout << "  Idioma: " << tts.getIdioma() << "\n";
        std::cout << "  Velocidade: " << tts.getVelocidade() << "\n";
        std::cout << "  🔊 Falando...\n";
        
        auto start = std::chrono::high_resolution_clock::now();
        tts.converterEReproduzir("Olá! Este é um teste da classe de síntese de voz.");
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "  ✅ Concluído em " << duration.count() << " ms\n\n";
        
        // Teste 2: Inglês rápido
        std::cout << "Teste #2: Inglês (velocidade rápida)\n";
        tts.setIdioma("en-US");
        tts.setVelocidade(1.5f);
        // Opcional: defina o device ID do seu fone para evitar BlackHole
        // Descubra com: say -a "?"  (ou system_profiler SPAudioDataType)
        // Exemplo: tts.setAudioDeviceId(67);
        std::cout << "  Idioma: " << tts.getIdioma() << "\n";
        std::cout << "  Velocidade: " << tts.getVelocidade() << "\n";
        std::cout << "  🔊 Falando...\n";
        
        start = std::chrono::high_resolution_clock::now();
        tts.converterEReproduzir("Hello! This is a test of the text to speech class.");
        end = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "  ✅ Concluído em " << duration.count() << " ms\n\n";
        
        // Teste 3: Português lento
        std::cout << "Teste #3: Português (velocidade lenta)\n";
        tts.setIdioma("pt");
        tts.setVelocidade(0.7f);
        std::cout << "  Idioma: " << tts.getIdioma() << "\n";
        std::cout << "  Velocidade: " << tts.getVelocidade() << "\n";
        std::cout << "  🔊 Falando...\n";
        
        start = std::chrono::high_resolution_clock::now();
        tts.converterEReproduzir("Falando devagar para melhor compreensão.");
        end = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        
        std::cout << "  ✅ Concluído em " << duration.count() << " ms\n\n";
        
        // Teste 4: Tipo de voz
        std::cout << "Teste #4: Tipo de voz MASCULINA\n";
        tts.setIdioma("en-US");
        tts.setTipoVoz(TipoVoz::MASCULINA);
        tts.setVelocidade(1.0f);
        std::cout << "  🔊 Falando...\n";
        
        tts.converterEReproduzir("Testing masculine voice.");
        
        std::cout << "  ✅ Concluído\n\n";
        
        std::cout << "═══════════════════════════════════════════════\n";
        std::cout << "✅ Todos os testes passaram!\n";
        std::cout << "\n💡 Classe TextToSpeech funcionando corretamente.\n";
        
        return 0;
        
    } catch (const TTSException& e) {
        std::cerr << "❌ Exceção TTS: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "❌ Exceção: " << e.what() << "\n";
        return 1;
    }
}

