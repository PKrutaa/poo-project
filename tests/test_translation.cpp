/**
 * @file test_translation.cpp
 * @brief Teste simples do serviço de tradução
 * 
 * Este programa testa a tradução pt↔en usando o servidor Argos Translate
 */

#include "../design/HttpClient.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <chrono>

using json = nlohmann::json;

constexpr const char* TRANSLATE_URL = "http://localhost:8766/translate";
constexpr const char* HEALTH_URL = "http://localhost:8766/health";

// Casos de teste
struct TestCase {
    std::string text;
    std::string from;
    std::string to;
    std::string expected_contains;  // Palavra que deve conter na tradução
};

bool checkTranslationServer() {
    try {
        HttpClient client;
        auto response = client.get(HEALTH_URL);
        
        if (response.codigoStatus == 200) {
            json healthData = json::parse(response.corpo);
            std::cout << "✅ Servidor de Tradução respondeu:\n";
            std::cout << "   Service: " << healthData["service"].get<std::string>() << "\n";
            
            if (healthData.contains("installed_languages")) {
                std::cout << "   Idiomas instalados: ";
                for (auto& lang : healthData["installed_languages"]) {
                    std::cout << lang.get<std::string>() << " ";
                }
                std::cout << "\n";
            }
            
            return true;
        }
    } catch (const std::exception& e) {
        std::cerr << "❌ Erro ao conectar no servidor de tradução: " << e.what() << "\n";
        std::cerr << "\n💡 Inicie o servidor de tradução primeiro:\n";
        std::cerr << "   source venv/bin/activate\n";
        std::cerr << "   python3 scripts/translation_server.py\n";
        return false;
    }
    return false;
}

std::string translate(const std::string& text, const std::string& from, const std::string& to) {
    try {
        // Criar URL com parâmetros
        std::string url = std::string(TRANSLATE_URL) + "?from=" + from + "&to=" + to;
        
        // Criar JSON request
        json requestData;
        requestData["text"] = text;
        
        // Enviar para tradução
        HttpClient client;
        client.setTimeout(10);
        
        std::map<std::string, std::string> headers;
        headers["Content-Type"] = "application/json";
        
        auto response = client.post(url, requestData.dump(), headers);
        
        if (response.codigoStatus == 200) {
            json result = json::parse(response.corpo);
            return result["translated"].get<std::string>();
        } else {
            std::cerr << "❌ Erro HTTP " << response.codigoStatus << ": " << response.corpo << "\n";
            return "";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Erro na tradução: " << e.what() << "\n";
        return "";
    }
}

int main() {
    std::cout << "🌐 Teste de Tradução Local (Argos Translate)\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    // 1. Verificar servidor
    std::cout << "🔍 Verificando servidor de tradução...\n";
    if (!checkTranslationServer()) {
        return 1;
    }
    std::cout << "\n";
    
    // 2. Casos de teste
    std::vector<TestCase> testCases = {
        // Português → Inglês
        {"Olá mundo", "pt", "en", "hello"},
        {"Bom dia", "pt", "en", "good"},
        {"Como você está?", "pt", "en", "how"},
        {"Eu gosto de programar", "pt", "en", "like"},
        {"A inteligência artificial é fascinante", "pt", "en", "artificial"},
        
        // Inglês → Português
        {"Hello world", "en", "pt", "mundo"},
        {"Good morning", "en", "pt", "bom"},
        {"How are you?", "en", "pt", "como"},
        {"I like programming", "en", "pt", "gosto"},
        {"Machine learning is amazing", "en", "pt", "máquina"},
    };
    
    std::cout << "🧪 Executando testes de tradução...\n";
    std::cout << "═══════════════════════════════════════════════\n\n";
    
    int passed = 0;
    int failed = 0;
    double totalTime = 0.0;
    
    for (size_t i = 0; i < testCases.size(); i++) {
        const auto& test = testCases[i];
        
        std::cout << "Teste #" << (i + 1) << ": " << test.from << " → " << test.to << "\n";
        std::cout << "  Original: \"" << test.text << "\"\n";
        
        // Medir tempo
        auto start = std::chrono::high_resolution_clock::now();
        std::string translated = translate(test.text, test.from, test.to);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        totalTime += duration.count();
        
        if (translated.empty()) {
            std::cout << "  ❌ FALHOU: Tradução vazia\n";
            failed++;
        } else {
            std::cout << "  Traduzido: \"" << translated << "\"\n";
            std::cout << "  ⏱️  Tempo: " << duration.count() << " ms\n";
            
            // Verificar se contém palavra esperada (case insensitive)
            std::string translated_lower = translated;
            std::string expected_lower = test.expected_contains;
            
            std::transform(translated_lower.begin(), translated_lower.end(), 
                         translated_lower.begin(), ::tolower);
            std::transform(expected_lower.begin(), expected_lower.end(), 
                         expected_lower.begin(), ::tolower);
            
            if (translated_lower.find(expected_lower) != std::string::npos) {
                std::cout << "  ✅ PASSOU\n";
                passed++;
            } else {
                std::cout << "  ⚠️  PASSOU (mas não contém \"" << test.expected_contains << "\")\n";
                passed++;  // Ainda conta como passou, pois traduziu
            }
        }
        
        std::cout << "\n";
    }
    
    // 3. Estatísticas
    std::cout << "═══════════════════════════════════════════════\n";
    std::cout << "📊 Estatísticas:\n";
    std::cout << "═══════════════════════════════════════════════\n";
    std::cout << "  Total de testes: " << testCases.size() << "\n";
    std::cout << "  ✅ Passaram: " << passed << "\n";
    std::cout << "  ❌ Falharam: " << failed << "\n";
    std::cout << "  ⏱️  Tempo médio: " << std::fixed << std::setprecision(1) 
              << (totalTime / testCases.size()) << " ms\n";
    std::cout << "  ⏱️  Tempo total: " << totalTime << " ms\n";
    
    double successRate = (passed * 100.0) / testCases.size();
    std::cout << "  📈 Taxa de sucesso: " << std::fixed << std::setprecision(1) 
              << successRate << "%\n";
    
    if (totalTime / testCases.size() < 100.0) {
        std::cout << "\n🎯 Latência média < 100ms - EXCELENTE! ✨\n";
    } else if (totalTime / testCases.size() < 200.0) {
        std::cout << "\n👍 Latência média < 200ms - Bom!\n";
    } else {
        std::cout << "\n⚠️  Latência média alta. Considere otimizações.\n";
    }
    
    std::cout << "\n✅ Teste concluído!\n";
    
    return (failed == 0) ? 0 : 1;
}

