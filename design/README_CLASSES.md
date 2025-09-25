# Documentação das Classes - Tradutor de Voz

## 📁 Conteúdo do Diretório Design

Este diretório contém toda a **arquitetura e design** do sistema para a **Etapa 1** do projeto final de POO:

### 🔧 Headers das Classes (.h)
- **`TradutorVoz.h`** - Classe principal (coordena tempo real)
- **`AudioListener.h`** - Captura contínua de áudio por batches
- **`SpeechToText.h`** - Conversão áudio → texto (STT)
- **`Translator.h`** - Tradução entre idiomas
- **`TextToSpeech.h`** - Síntese de fala + reprodução direta (TTS)
- **`HttpClient.h`** - Cliente HTTP para APIs
- **`Exceptions.h`** - Hierarquia de exceções

### 📊 Documentação
- **`README.md`** - Documentação geral do projeto
- **`diagramas_uml.md`** - Diagramas UML completos
- **`CMakeLists.txt`** - Configuração de build

---

## 🏗️ Arquitetura das Classes

### Classe Principal: `TradutorVoz`
```cpp
class TradutorVoz {
    // Orquestra todo o processo de tradução
    // Implementa Facade Pattern
    // Gerencia threading e sincronização
};
```

### Pipeline de Processamento em Tempo Real:
```
AudioListener → [Batch 3s] → SpeechToText → Translator → TextToSpeech → 🔊 Reprodução Direta
```

### Fluxo de Dados (Contínuo por Batches):
1. **`AudioListener`** captura áudio **continuamente** em batches de 3s
2. **`SpeechToText`** converte batch de áudio em texto
3. **`Translator`** traduz texto para idioma alvo **imediatamente**
4. **`TextToSpeech`** gera áudio sintetizado e **reproduz diretamente**
5. **`TradutorVoz`** coordena todo o pipeline e salva histórico
6. **Loop infinito** - processo se repete continuamente

---

## 🎯 Conceitos de POO Aplicados

### ✅ Encapsulamento
- Atributos privados em todas as classes
- Métodos get/set com validação
- Interface pública limpa e bem definida

### ✅ Herança
```cpp
TradutorException
├── AudioException
├── STTException  
├── TranslationException
├── TTSException
├── ConfigurationException
└── NetworkException
```

### ✅ Polimorfismo
- Métodos virtuais para extensibilidade
- Strategy Pattern para diferentes APIs
- Interfaces consistentes

### ✅ Abstração
- Separação clara de responsabilidades
- Interfaces bem definidas
- Complexidade interna oculta

---

## 🔧 Padrões de Design

### 1. **Facade Pattern**
- **Classe:** `TradutorVoz`
- **Objetivo:** Simplificar interface do sistema complexo

### 2. **Observer Pattern** 
- **Classe:** `AudioListener`
- **Objetivo:** Notificações assíncronas de novos dados

### 3. **Strategy Pattern**
- **Classes:** `SpeechToText`, `Translator`, `TextToSpeech`
- **Objetivo:** Trocar implementações de API facilmente

### 4. **Exception Handling**
- **Hierarquia:** Exceções específicas por componente
- **Objetivo:** Tratamento robusto de erros

---

## 📋 Especificações Técnicas

### Dependências
- **PortAudio** - Captura/reprodução de áudio
- **libcurl** - Requisições HTTP
- **nlohmann/json** - Parsing JSON
- **std::thread** - Threading

### APIs Externas
- Google Speech-to-Text API
- Google Translate API  
- Google Text-to-Speech API

### Threading
- Captura de áudio em thread separada
- Processamento assíncrono em pipeline
- Sincronização com mutex

---

## 🚀 Como Usar Esta Arquitetura

### Para Etapa 2 (Implementação):
1. Implementar os arquivos `.cpp` correspondentes
2. Configurar chaves de API em arquivo JSON
3. Compilar usando CMake
4. Testar interface CLI

### Exemplo de Uso:
```cpp
#include "TradutorVoz.h"

int main() {
    TradutorVoz tradutor;
    tradutor.inicializar();
    tradutor.configurarIdiomas("pt-BR", "en-US");
    tradutor.iniciarTraducao();
    // ... sistema roda continuamente
    return 0;
}
```

---

## 📊 Métricas da Arquitetura

- **7 classes** principais definidas (removido AudioPlayer)
- **4 padrões de design** aplicados  
- **7 tipos de exceção** específicas
- **Threading** com 2 threads (captura + processamento)
- **APIs RESTful** integradas
- **Processamento em tempo real** por batches

Esta arquitetura está **completa para Etapa 1** e segue rigorosamente os princípios de POO exigidos na disciplina.

---

**Próxima Etapa:** Implementação dos arquivos `.cpp` e interface CLI funcional.
