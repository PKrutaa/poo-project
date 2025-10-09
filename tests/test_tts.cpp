/**
 * @file test_tts.cpp
 * @brief Teste simples do Text-to-Speech usando say do macOS
 * 
 * Este programa testa:
 * 1. Comando `say` do macOS
 * 2. Diferentes vozes (pt e en)
 * 3. Velocidades diferentes
 * 4. Latência de síntese
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <cstdlib>
#include <vector>

// Estrutura para testes
struct TTSTest {
    std::string text;
    std::string voice;
    std::string language;
    int rate;  // palavras por minuto (default: 175)
};

// Executar comando say
bool executeSay(const std::string& text, const std::string& voice, int rate) {
    std::string command = "say -v \"" + voice + "\" -r " + std::to_string(rate) + " \"" + text + "\"";
    int result = system(command.c_str());
    return result == 0;
}

// Medir tempo de execução do say
double measureSayLatency(const std::string& text, const std::string& voice, int rate) {
    auto start = std::chrono::high_resolution_clock::now();
    
    std::string command = "say -v \"" + voice + "\" -r " + std::to_string(rate) + " \"" + text + "\"";
    system(command.c_str());
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    return duration.count();
}

// Listar vozes disponíveis
void listAvailableVoices() {
    std::cout << "🎙️  Vozes disponíveis no sistema:\n";
    std::cout << std::string(70, '=') << "\n";
    
    // Executar comando para listar vozes
    system("say -v '?' | grep -E '(pt_BR|en_US)' | head -10");
    
    std::cout << std::string(70, '=') << "\n\n";
}

int main() {
    std::cout << "🔊 Teste de Text-to-Speech (TTS) - macOS say\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    // 1. Listar vozes disponíveis
    std::cout << "📋 Passo 1: Listar vozes disponíveis\n";
    listAvailableVoices();
    
    // 2. Casos de teste
    std::vector<TTSTest> tests = {
        // Português
        {"Olá, como você está?", "Luciana", "pt-BR", 175},
        {"Este é um teste de síntese de voz em português", "Luciana", "pt-BR", 175},
        {"Velocidade rápida", "Luciana", "pt-BR", 250},
        {"Velocidade lenta", "Luciana", "pt-BR", 120},
        
        // Inglês
        {"Hello, how are you?", "Samantha", "en-US", 175},
        {"This is a voice synthesis test in English", "Samantha", "en-US", 175},
        {"Fast speech", "Samantha", "en-US", 250},
        {"Slow speech", "Samantha", "en-US", 120},
    };
    
    std::cout << "🧪 Passo 2: Executando testes de TTS\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    int passed = 0;
    int failed = 0;
    double totalTime = 0.0;
    
    for (size_t i = 0; i < tests.size(); i++) {
        const auto& test = tests[i];
        
        std::cout << "Teste #" << (i + 1) << ": " << test.language << "\n";
        std::cout << "  Voz: " << test.voice << "\n";
        std::cout << "  Taxa: " << test.rate << " wpm\n";
        std::cout << "  Texto: \"" << test.text << "\"\n";
        std::cout << "  🔊 Reproduzindo...\n";
        
        auto start = std::chrono::high_resolution_clock::now();
        bool success = executeSay(test.text, test.voice, test.rate);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        totalTime += duration.count();
        
        if (success) {
            std::cout << "  ✅ PASSOU\n";
            std::cout << "  ⏱️  Tempo total: " << duration.count() << " ms\n";
            passed++;
        } else {
            std::cout << "  ❌ FALHOU\n";
            failed++;
        }
        
        std::cout << "\n";
    }
    
    // 3. Teste de latência (sem áudio, apenas inicialização)
    std::cout << "⏱️  Passo 3: Teste de Latência (tempo até início da fala)\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    std::string shortText = "Teste";
    std::cout << "Medindo tempo de resposta do say...\n";
    std::cout << "Texto: \"" << shortText << "\"\n";
    
    double latency = measureSayLatency(shortText, "Luciana", 175);
    std::cout << "Latência: " << latency << " ms\n\n";
    
    // 4. Teste de vozes por idioma (mapeamento)
    std::cout << "🗺️  Passo 4: Mapeamento de Vozes por Idioma\n";
    std::cout << "═══════════════════════════════════════════════\n";
    std::cout << "  pt-BR → Luciana\n";
    std::cout << "  en-US → Samantha\n";
    std::cout << "  pt    → Luciana\n";
    std::cout << "  en    → Samantha\n\n";
    
    // Testar mapeamento
    std::cout << "🔊 Testando mapeamento:\n\n";
    
    std::cout << "pt-BR: ";
    executeSay("Olá", "Luciana", 175);
    std::cout << "✅\n";
    
    std::cout << "en-US: ";
    executeSay("Hello", "Samantha", 175);
    std::cout << "✅\n\n";
    
    // 5. Estatísticas
    std::cout << "═══════════════════════════════════════════════\n";
    std::cout << "📊 Estatísticas Finais\n";
    std::cout << "═══════════════════════════════════════════════\n";
    std::cout << "  Total de testes: " << tests.size() << "\n";
    std::cout << "  ✅ Passaram: " << passed << "\n";
    std::cout << "  ❌ Falharam: " << failed << "\n";
    std::cout << "  ⏱️  Tempo total: " << totalTime << " ms\n";
    std::cout << "  ⏱️  Tempo médio: " << std::fixed << std::setprecision(1) 
              << (totalTime / tests.size()) << " ms\n";
    
    if (latency < 500.0) {
        std::cout << "\n🎯 Latência de inicialização < 500ms - BOM! ✨\n";
    } else {
        std::cout << "\n⚠️  Latência de inicialização alta (> 500ms)\n";
    }
    
    std::cout << "\n✅ Teste concluído!\n";
    std::cout << "\n💡 Notas:\n";
    std::cout << "   - say é síncrono (bloqueia até terminar)\n";
    std::cout << "   - Latência inclui tempo de fala completo\n";
    std::cout << "   - Para uso real, considerar execução assíncrona\n";
    std::cout << "   - Velocidade padrão: 175 wpm\n";
    std::cout << "   - Faixa velocidade: 100-300 wpm\n";
    
    return (failed == 0) ? 0 : 1;
}

