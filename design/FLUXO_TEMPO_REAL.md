# Fluxo de Processamento em Tempo Real

## 📋 Como o Sistema Funciona

### 🔄 **Processamento Contínuo por Batches**

O sistema funciona com **processamento em tempo real por batches**, onde:

1. **AudioListener** captura áudio **continuamente** do microfone
2. A cada **X segundos** (configurável), um batch é processado
3. **STT → Tradução → TTS** é executado **imediatamente** no batch
4. O áudio traduzido é **reproduzido instantaneamente**
5. O processo **continua indefinidamente**

---

## 🎯 **Fluxo Detalhado**

### **Thread Principal (TradutorVoz)**
```cpp
while (traducaoAtiva) {
    // 1. Aguarda batch estar pronto (ex: 3 segundos de áudio)
    // 2. Processa batch: STT → Tradução → TTS
    // 3. Reproduz resultado imediatamente
    // 4. Salva no histórico
    // 5. Continua para próximo batch
}
```

### **Thread de Captura (AudioListener)**
```cpp
while (estaCapturando) {
    // Captura áudio continuamente
    // Adiciona ao batch atual
    // Quando batch atinge duração configurada → notifica TradutorVoz
}
```

---

## 🏗️ **Arquitetura Simplificada**

### **4 Classes Principais:**

1. **`AudioListener`** - Captura contínua de áudio
   - Grava áudio do microfone em tempo real
   - Acumula em batches de duração configurável
   - Notifica quando batch está pronto

2. **`SpeechToText`** - Converte batch de áudio → texto
   - Processa batch completo de uma vez
   - Retorna texto reconhecido

3. **`Translator`** - Traduz texto reconhecido
   - Tradução instantânea do texto
   - Cache para otimizar traduções repetidas

4. **`TextToSpeech`** - Converte texto → áudio e reproduz
   - Gera áudio sintetizado
   - **Reproduz imediatamente** (sem player separado)

5. **`TradutorVoz`** - Coordena tudo em tempo real
   - Gerencia o loop contínuo
   - Coordena o pipeline de processamento
   - Mantém histórico de traduções

---

## ⏱️ **Timeline de Execução**

```
Segundos:   0    3    6    9    12   15   18
           ├────┤────┤────┤────┤────┤────┤
Captura:   [Batch1][Batch2][Batch3][Batch4]...
Processo:       └→STT→Trad→TTS→🔊
                     └→STT→Trad→TTS→🔊
                          └→STT→Trad→TTS→🔊
```

**Explicação:**
- **0-3s**: Captura Batch1
- **3s**: Processa Batch1 (STT+Tradução+TTS+Reprodução)
- **3-6s**: Captura Batch2 (paralelo ao processamento)
- **6s**: Processa Batch2
- E assim por diante...

---

## 🔧 **Método Principal: TradutorVoz**

```cpp
class TradutorVoz {
    // Não tem fila complexa - apenas processamento direto
    // Callback do AudioListener chama processamento imediato
    // TTS reproduz diretamente sem precisar de player
    
public:
    void iniciarTraducaoTempoReal() {
        // Inicia captura de áudio
        // Inicia thread de processamento
        // Loop infinito processando batches
    }
    
private:
    void onNovoAudioCapturado(batch) {
        // 1. STT no batch
        // 2. Traduzir texto
        // 3. TTS e reproduzir
        // 4. Salvar histórico
    }
};
```

---

## 🎤 **Exemplo de Uso**

```cpp
// Criar tradutor
TradutorVoz tradutor;
tradutor.inicializar();

// Configurar idiomas
tradutor.configurarIdiomas("pt-BR", "en-US");

// Iniciar tradução contínua em tempo real
tradutor.iniciarTraducaoTempoReal();

// Sistema roda indefinidamente:
// Fala em português → Ouve em inglês instantaneamente
// A cada 3 segundos um novo batch é processado

// Para parar
tradutor.pararTraducaoTempoReal();
```

---

## ✅ **Vantagens desta Arquitetura**

1. **Simplicidade** - Sem player separado, TTS reproduz direto
2. **Tempo Real** - Processamento imediato por batches
3. **Contínuo** - Loop infinito sem interrupções
4. **Eficiente** - Uma thread para captura, uma para processamento
5. **Modular** - Cada classe tem responsabilidade única e clara

Esta arquitetura é **muito mais simples** e focada no seu objetivo: **tradução contínua em tempo real por batches**!
