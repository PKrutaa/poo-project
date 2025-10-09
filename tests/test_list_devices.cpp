/**
 * @file test_list_devices.cpp
 * @brief Utilitário para listar devices de áudio disponíveis
 * 
 * Use este programa para descobrir qual device usar para captura de áudio do sistema.
 */

#include "../design/AudioListener.h"
#include <iostream>

int main() {
    std::cout << "🔍 Listando Devices de Áudio\n";
    std::cout << "═══════════════════════════════\n";
    
    // Listar todos os devices
    std::string devices = AudioListener::listarDispositivos();
    std::cout << devices << std::endl;
    
    // Verificar se BlackHole existe
    std::cout << "\n🔎 Verificando dispositivos de loopback...\n";
    std::cout << std::string(50, '-') << "\n";
    
    if (AudioListener::dispositivoExiste("BlackHole")) {
        std::cout << "✅ BlackHole encontrado! Você está pronto para capturar áudio do sistema.\n";
    } else {
        std::cout << "❌ BlackHole NÃO encontrado.\n";
        std::cout << "\n📝 Para capturar áudio do SISTEMA (não do microfone):\n";
        std::cout << "   1. Instale o BlackHole:\n";
        std::cout << "      brew install blackhole-2ch\n";
        std::cout << "   2. Configure como dispositivo de saída nas Preferências do Sistema\n";
        std::cout << "   3. (Opcional) Crie um Multi-Output Device para ouvir E capturar\n";
    }
    
    // Verificar outros devices de loopback conhecidos
    if (AudioListener::dispositivoExiste("Soundflower")) {
        std::cout << "ℹ️  Soundflower encontrado (alternativa ao BlackHole)\n";
    }
    if (AudioListener::dispositivoExiste("Loopback")) {
        std::cout << "ℹ️  Loopback encontrado (alternativa comercial)\n";
    }
    
    std::cout << "\n💡 Dica: Use setDispositivoPorNome(\"nome\") ou setDispositivoPorIndice(N)\n";
    std::cout << "   antes de iniciarCaptura() para especificar o device.\n";
    
    return 0;
}


