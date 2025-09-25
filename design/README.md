# Tradutor de Voz - Projeto Final POO

Sistema de tradução de voz em tempo real desenvolvido em C++ para a disciplina de Programação Orientada a Objetos.

## 📋 Descrição do Projeto

O Tradutor de Voz é um sistema que captura áudio do microfone, converte para texto usando Speech-to-Text (STT), traduz para outro idioma e reproduz o resultado usando Text-to-Speech (TTS).

### Funcionalidades Principais
- ✅ Captura de áudio em tempo real
- ✅ Reconhecimento de fala (STT)
- ✅ Tradução entre idiomas
- ✅ Síntese de fala (TTS)
- ✅ Histórico de traduções
- ✅ Interface CLI e GUI

## 🏗️ Arquitetura

### Classes Principais

1. **`TradutorVoz`** - Classe controladora principal
2. **`AudioListener`** - Captura de áudio do microfone
3. **`SpeechToText`** - Conversão de áudio para texto
4. **`Translator`** - Tradução entre idiomas
5. **`TextToSpeech`** - Síntese de fala
6. **`AudioPlayer`** - Reprodução de áudio

### Padrões de Design Utilizados
- **Facade Pattern** - `TradutorVoz` como interface simplificada
- **Observer Pattern** - Notificações de eventos de áudio
- **Strategy Pattern** - Diferentes implementações de APIs
- **Exception Handling** - Hierarquia de exceções específicas

## 🛠️ Tecnologias e Dependências

### Bibliotecas C++
- **PortAudio** - Captura e reprodução de áudio
- **libcurl** - Requisições HTTP para APIs
- **nlohmann/json** - Parsing de JSON
- **std::thread** - Threading para processamento assíncrono

### APIs Externas
- Google Speech-to-Text API
- Google Translate API
- Google Text-to-Speech API

## 📁 Estrutura do Projeto

```
final-project/
├── CMakeLists.txt          # Configuração do CMake
├── README.md               # Este arquivo
├── cursor.rules            # Regras do projeto
├── src/                    # Código fonte (.cpp)
├── include/                # Headers (.h)
├── docs/                   # Documentação
│   ├── arquitetura_etapa1.md
│   └── diagramas_uml.md
├── tests/                  # Testes unitários
├── assets/                 # Recursos
└── build/                  # Arquivos compilados
```

## 🚀 Como Compilar e Executar

### Pré-requisitos
```bash
# Ubuntu/Debian
sudo apt install build-essential cmake libportaudio2-dev libcurl4-openssl-dev nlohmann-json3-dev

# macOS (com Homebrew)
brew install cmake portaudio curl nlohmann-json

# Windows (com vcpkg)
vcpkg install portaudio curl nlohmann-json
```

### Compilação
```bash
# Criar diretório de build
mkdir build && cd build

# Configurar com CMake
cmake ..

# Compilar
make -j$(nproc)

# Ou usar CMake
cmake --build . --parallel
```

### Execução
```bash
# Interface CLI
./bin/tradutor_cli

# Executar testes (se compilados)
./bin/tradutor_tests
```

## 📋 Etapas de Desenvolvimento

### ✅ Etapa 1 - Arquitetura (Atual)
- [x] Definição das classes principais
- [x] Diagramas UML
- [x] Documentação da arquitetura
- [x] Headers com interfaces públicas

### 🔄 Etapa 2 - Implementação CLI
- [ ] Implementação das classes base
- [ ] Interface de linha de comando
- [ ] Testes unitários básicos
- [ ] Integração com APIs

### 🔄 Etapa 3 - Interface Gráfica
- [ ] Interface gráfica (Qt ou similar)
- [ ] Funcionalidades avançadas
- [ ] Configurações persistentes
- [ ] Documentação completa

## 🔧 Configuração das APIs

### Chaves de API Necessárias
Crie um arquivo `config/api_keys.json`:

```json
{
    "google_speech_api_key": "sua_chave_aqui",
    "google_translate_api_key": "sua_chave_aqui",
    "google_tts_api_key": "sua_chave_aqui"
}
```

### Exemplo de Uso

```cpp
#include "TradutorVoz.h"

int main() {
    try {
        // Criar tradutor com configuração padrão
        TradutorVoz tradutor;
        
        // Inicializar sistema
        if (!tradutor.inicializar()) {
            std::cerr << "Erro ao inicializar sistema" << std::endl;
            return 1;
        }
        
        // Configurar idiomas
        tradutor.configurarIdiomas("pt-BR", "en-US");
        
        // Iniciar tradução contínua
        tradutor.iniciarTraducao();
        
        // Aguardar input do usuário para parar
        std::cout << "Pressione Enter para parar..." << std::endl;
        std::cin.get();
        
        // Parar tradução
        tradutor.pararTraducao();
        
    } catch (const TradutorException& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
```

## 📝 Critérios de Avaliação

- **Aplicação de conceitos OOP** (25%)
- **Qualidade da arquitetura** (20%)
- **Funcionalidade** (20%)
- **Qualidade do código** (15%)
- **Documentação** (10%)
- **Apresentação** (10%)

## 👥 Informações do Projeto

- **Disciplina:** Programação Orientada a Objetos
- **Instituição:** Universidade Federal de Mato Grosso
- **Semestre:** 2025/1
- **Tipo:** Projeto Final Individual

## 📄 Licença

Este projeto é desenvolvido para fins acadêmicos como parte da disciplina de POO.
