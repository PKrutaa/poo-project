/**
 * @file main_cli.cpp
 * @brief Interface de linha de comando para o Tradutor de Voz
 * @author Seu Nome
 * @date 2025
 */

#include "../design/TradutorVoz.h"
#include "../design/Exceptions.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <thread>
#include <chrono>

/**
 * @brief Imprime o cabeçalho do programa
 */
void imprimirCabecalho() {
    std::cout << "============================================\n";
    std::cout << "        TRADUTOR DE VOZ - POO 2025\n";
    std::cout << "============================================\n\n";
}

/**
 * @brief Imprime o menu principal
 */
void imprimirMenu() {
    std::cout << "\n--- MENU PRINCIPAL ---\n";
    std::cout << "1. Tradução em Tempo Real\n";
    std::cout << "2. Tradução Única\n";
    std::cout << "3. Configurar Idiomas\n";
    std::cout << "4. Visualizar Histórico\n";
    std::cout << "5. Configurações do Sistema\n";
    std::cout << "6. Testar Conectividade\n";
    std::cout << "7. Status do Sistema\n";
    std::cout << "0. Sair\n";
    std::cout << "Escolha uma opção: ";
}

/**
 * @brief Executa tradução em tempo real
 * @param tradutor Referência para o objeto TradutorVoz
 */
void executarTraducaoTempoReal(TradutorVoz& tradutor) {
    std::cout << "\n=== TRADUÇÃO EM TEMPO REAL ===\n";
    std::cout << "Iniciando captura de áudio...\n";
    std::cout << "Fale no microfone. Pressione Enter para parar.\n\n";
    
    try {
        tradutor.iniciarTraducaoTempoReal();
        std::cin.ignore();
        std::cin.get();
        tradutor.pararTraducaoTempoReal();
        std::cout << "\nTradução em tempo real finalizada.\n";
    } catch (const TradutorException& e) {
        std::cerr << "Erro na tradução: " << e.what() << std::endl;
    }
}

/**
 * @brief Executa uma única tradução
 * @param tradutor Referência para o objeto TradutorVoz
 */
void executarTraducaoUnica(TradutorVoz& tradutor) {
    std::cout << "\n=== TRADUÇÃO ÚNICA ===\n";
    std::cout << "Fale agora... (será capturado e processado em tempo real)\n";
    std::cout << "Duração: " << tradutor.getDuracaoBatch() << " segundos\n";
    
    try {
        // Inicia tradução por tempo limitado
        tradutor.iniciarTraducaoTempoReal();
        
        // Aguarda duração de um batch
        std::this_thread::sleep_for(
            std::chrono::milliseconds(static_cast<int>(tradutor.getDuracaoBatch() * 1000))
        );
        
        tradutor.pararTraducaoTempoReal();
        std::cout << "\nTradução única finalizada.\n";
    } catch (const TradutorException& e) {
        std::cerr << "Erro na tradução: " << e.what() << std::endl;
    }
}

/**
 * @brief Permite configurar idiomas de origem e destino
 * @param tradutor Referência para o objeto TradutorVoz
 */
void configurarIdiomas(TradutorVoz& tradutor) {
    std::cout << "\n=== CONFIGURAÇÃO DE IDIOMAS ===\n";
    
    ConfiguracaoSistema config = tradutor.obterConfiguracoes();
    std::cout << "Idioma atual de origem: " << config.idiomaOrigem << std::endl;
    std::cout << "Idioma atual de destino: " << config.idiomaDestino << std::endl;
    
    std::cout << "\nOpcões disponíveis:\n";
    std::cout << "pt-BR (Português Brasil)\n";
    std::cout << "en-US (Inglês Americano)\n";
    std::cout << "es-ES (Espanhol)\n";
    std::cout << "fr-FR (Francês)\n";
    std::cout << "de-DE (Alemão)\n";
    std::cout << "it-IT (Italiano)\n";
    
    std::string origem, destino;
    std::cout << "\nNovo idioma de origem: ";
    std::cin >> origem;
    std::cout << "Novo idioma de destino: ";
    std::cin >> destino;
    
    tradutor.configurarIdiomas(origem, destino);
    std::cout << "Idiomas configurados com sucesso!\n";
}

/**
 * @brief Exibe o histórico de traduções
 * @param tradutor Referência para o objeto TradutorVoz
 */
void visualizarHistorico(TradutorVoz& tradutor) {
    std::cout << "\n=== HISTÓRICO DE TRADUÇÕES ===\n";
    
    auto historico = tradutor.obterHistorico();
    
    if (historico.empty()) {
        std::cout << "Nenhuma tradução no histórico.\n";
        return;
    }
    
    std::cout << std::left << std::setw(20) << "Data/Hora" 
              << std::setw(30) << "Original" 
              << std::setw(30) << "Traduzido" 
              << std::setw(10) << "Idiomas\n";
    std::cout << std::string(90, '-') << std::endl;
    
    for (const auto& entrada : historico) {
        std::tm* tm_info = std::localtime(&entrada.timestamp);
        char buffer[20];
        std::strftime(buffer, 20, "%d/%m %H:%M:%S", tm_info);
        
        std::string original = entrada.textoOriginal.length() > 25 ? 
                              entrada.textoOriginal.substr(0, 22) + "..." : 
                              entrada.textoOriginal;
        std::string traduzido = entrada.textoTraduzido.length() > 25 ? 
                               entrada.textoTraduzido.substr(0, 22) + "..." : 
                               entrada.textoTraduzido;
        
        std::cout << std::left << std::setw(20) << buffer
                  << std::setw(30) << original
                  << std::setw(30) << traduzido
                  << entrada.idiomaOrigem << "→" << entrada.idiomaDestino << std::endl;
    }
    
    std::cout << "\nOpções:\n";
    std::cout << "1. Limpar histórico\n";
    std::cout << "0. Voltar\n";
    std::cout << "Escolha: ";
    
    int opcao;
    std::cin >> opcao;
    
    if (opcao == 1) {
        tradutor.limparHistorico();
        std::cout << "Histórico limpo com sucesso!\n";
    }
}

/**
 * @brief Menu de configurações do sistema
 * @param tradutor Referência para o objeto TradutorVoz
 */
void menuConfiguracoes(TradutorVoz& tradutor) {
    std::cout << "\n=== CONFIGURAÇÕES DO SISTEMA ===\n";
    
    ConfiguracaoSistema config = tradutor.obterConfiguracoes();
    
    std::cout << "Configurações atuais:\n";
    std::cout << "• Idioma origem: " << config.idiomaOrigem << std::endl;
    std::cout << "• Idioma destino: " << config.idiomaDestino << std::endl;
    std::cout << "• Velocidade da fala: " << config.velocidadeFala << std::endl;
    std::cout << "• Volume: " << config.volumeAudio << std::endl;
    std::cout << "• Confiabilidade mínima STT: " << config.confiabilidadeMinima << std::endl;
    std::cout << "• Duração do batch (s): " << config.duracaoBatch << std::endl;
    std::cout << "• Modo verboso: " << (config.modoVerboso ? "sim" : "não") << std::endl;
    
    std::cout << "\nAlterar configurações? (s/n): ";
    char resposta;
    std::cin >> resposta;
    
    if (resposta == 's' || resposta == 'S') {
        std::cout << "Nova velocidade da fala (0.5-2.0): ";
        std::cin >> config.velocidadeFala;
        
        std::cout << "Novo volume (0.0-1.0): ";
        std::cin >> config.volumeAudio;
        
        std::cout << "Nova confiabilidade mínima (0.0-1.0): ";
        std::cin >> config.confiabilidadeMinima;

        std::cout << "Nova duração do batch em segundos (0.2-5.0): ";
        std::cin >> config.duracaoBatch;

        std::cout << "Ativar modo verboso? (s/n): ";
        char verboso;
        std::cin >> verboso;
        config.modoVerboso = (verboso == 's' || verboso == 'S');
        
        if (tradutor.atualizarConfiguracoes(config)) {
            std::cout << "Configurações atualizadas com sucesso!\n";
        } else {
            std::cout << "Erro ao atualizar configurações.\n";
        }
    }
}

/**
 * @brief Testa conectividade com as APIs
 * @param tradutor Referência para o objeto TradutorVoz
 */
void testarConectividade(TradutorVoz& tradutor) {
    std::cout << "\n=== TESTE DE CONECTIVIDADE ===\n";
    std::cout << "Testando conexão com APIs...\n";
    
    if (tradutor.testarConectividade()) {
        std::cout << "✅ Todas as APIs estão acessíveis!\n";
    } else {
        std::cout << "❌ Problemas de conectividade detectados.\n";
        std::cout << "Verifique sua conexão de internet e chaves de API.\n";
    }
}

/**
 * @brief Exibe status detalhado do sistema
 * @param tradutor Referência para o objeto TradutorVoz
 */
void exibirStatusSistema(TradutorVoz& tradutor) {
    std::cout << "\n=== STATUS DO SISTEMA ===\n";
    std::cout << tradutor.obterStatusSistema() << std::endl;
}

/**
 * @brief Função principal do programa CLI
 */
int main() {
    imprimirCabecalho();
    
    try {
        // Criar e inicializar o tradutor
        TradutorVoz tradutor;
        
        std::cout << "Inicializando sistema...\n";
        if (!tradutor.inicializar()) {
            std::cerr << "❌ Falha na inicialização do sistema.\n";
            std::cerr << "Verifique as configurações e chaves de API.\n";
            return 1;
        }
        
        std::cout << "✅ Sistema inicializado com sucesso!\n";
        
        // Loop principal do menu
        int opcao = -1;
        while (opcao != 0) {
            imprimirMenu();
            std::cin >> opcao;
            
            switch (opcao) {
                case 1:
                    executarTraducaoTempoReal(tradutor);
                    break;
                case 2:
                    executarTraducaoUnica(tradutor);
                    break;
                case 3:
                    configurarIdiomas(tradutor);
                    break;
                case 4:
                    visualizarHistorico(tradutor);
                    break;
                case 5:
                    menuConfiguracoes(tradutor);
                    break;
                case 6:
                    testarConectividade(tradutor);
                    break;
                case 7:
                    exibirStatusSistema(tradutor);
                    break;
                case 0:
                    std::cout << "Encerrando sistema...\n";
                    break;
                default:
                    std::cout << "Opção inválida! Tente novamente.\n";
                    break;
            }
        }
        
    } catch (const ConfigurationException& e) {
        std::cerr << "❌ Erro de configuração: " << e.what() << std::endl;
        std::cerr << "Verifique o arquivo de configuração e chaves de API.\n";
        return 1;
    } catch (const TradutorException& e) {
        std::cerr << "❌ Erro do sistema: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "❌ Erro inesperado: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "Programa finalizado com sucesso!\n";
    return 0;
}
