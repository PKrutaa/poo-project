# 🎤 Tradutor de Voz em Tempo Real - pt-BR ↔ en-US

Sistema de tradução de voz em tempo real 100% local, capaz de capturar áudio do sistema, transcrever, traduzir e reproduzir a tradução.

**Configuração Padrão**: Captura áudio em **INGLÊS** → Traduz para **PORTUGUÊS** 🇬🇧→🇧🇷

---

## 🚀 Como Rodar o Sistema Completo

### 📋 Pré-requisitos

1. **macOS** (testado em macOS 13+)
2. **BlackHole** instalado
3. **Homebrew** instalado
4. **Python 3.9+**
5. **CMake** e **compilador C++17**

---

## 🔧 Setup Inicial (Fazer UMA Vez)

### 1️⃣ Instalar Dependências do Sistema

```bash
# Instalar BlackHole (driver de áudio virtual)
brew install blackhole-2ch

# Instalar dependências C++
brew install portaudio nlohmann-json cmake curl
```

### 2️⃣ Configurar Audio MIDI Setup (Multi-Output Device)

**⚠️ IMPORTANTE**: Para ouvir E capturar ao mesmo tempo!

1. Abra **Audio MIDI Setup**:
   - Vá em **Aplicativos → Utilitários → Audio MIDI Setup**
   - Ou pesquise por "Audio MIDI Setup" no Spotlight

2. Crie um **Multi-Output Device**:
   - Clique no botão **+** (canto inferior esquerdo)
   - Selecione **"Create Multi-Output Device"**

3. Configure o Multi-Output:
   - Marque ✅ **Seu Fone/Alto-falante** (para você ouvir)
   - Marque ✅ **BlackHole 2ch** (para o programa capturar)
   - **IMPORTANTE**: Mantenha seu fone ACIMA do BlackHole na lista

4. Renomeie (opcional):
   - Clique com botão direito → "Rename"
   - Sugestão: "Multi-Output (Fone + BlackHole)"

5. Configure como saída padrão:
   - Vá em **Preferências do Sistema → Som → Saída**
   - Selecione o **"Multi-Output Device"** que você criou

### 3️⃣ Instalar Dependências Python

```bash
cd /Users/Kruta/facul/POO/final-project

# Criar e ativar ambiente virtual
python3 -m venv venv
source venv/bin/activate

# Instalar dependências
pip install -r scripts/requirements.txt
```

**Nota**: Na primeira execução, os servidores baixarão modelos (~300MB total). Isso pode levar alguns minutos.

### 4️⃣ Compilar o Projeto

```bash
# Na raiz do projeto
mkdir -p build
cd build
cmake ..
cmake --build . -j

# Voltar para raiz
cd ..
```

---

## ▶️ EXECUTAR O SISTEMA COMPLETO

Você precisa de **3 terminais** abertos simultaneamente.

### Terminal 1️⃣: Servidor STT (Speech-to-Text)

```bash
cd /Users/Kruta/facul/POO/final-project
source venv/bin/activate
python3 scripts/stt_server.py
```

**Aguarde ver**:
```
✅ Modelo carregado! Device: cpu, Compute type: int8
📡 Rodando em: http://localhost:8765
```

### Terminal 2️⃣: Servidor de Tradução

```bash
cd /Users/Kruta/facul/POO/final-project
source venv/bin/activate
python3 scripts/translation_server.py
```

**Aguarde ver**:
```
✅ Argos Translate inicializado!
📡 Rodando em: http://localhost:8766
```

**Nota**: Na primeira vez, baixará pacotes pt↔en (~100MB). Aguarde!

### Terminal 3️⃣: Programa Principal (CLI Etapa 2)

Pipeline Completo (Captura + STT en + Tradução en→pt + TTS opcional)
```bash
./build/bin/test_full_pipeline
```

### Modo automático (recomendado)

Para subir os servidores (STT e Tradução), compilar e executar o pipeline em um único comando:

```bash
./run_system.sh
```

O script:
- cria/ativa venv e instala deps (scripts/requirements.txt)
- inicia STT (8765) e Tradução (8766) em background
- aguarda health check de ambos
- compila e executa `./build/bin/test_full_pipeline`

## 🎬 Como Usar

1. **Certifique-se** que os 3 terminais estão rodando
2. **Reproduza áudio em INGLÊS** no seu computador:
   - YouTube, Spotify, chamada do Google Meet/Zoom, etc.
   - **Importante**: Configure o áudio do aplicativo para sair pelo Multi-Output

3. O programa irá:
   - 📥 Capturar o áudio (batches de 3 segundos)
   - 🎤 Transcrever para texto (inglês)
   - 🌐 Traduzir para português
   - 💬 Mostrar resultado no terminal

4. Para **parar**: Pressione `Ctrl+C` no Terminal 3

---

## 📊 Exemplo de Saída

```
═══════════════════════════════════════════════════════════════════════════════
🎤 Pipeline #1 - English → Português
═══════════════════════════════════════════════════════════════════════════════

📝 Etapa 1: Transcrição (STT)
   Idioma: en
   ✅ Transcrito: "Hello, how are you doing today?"
   ⏱️  Tempo STT: 847 ms

🌐 Etapa 2: Tradução
   Direção: en → pt
   ✅ Traduzido: "Olá, como você está hoje?"
   ⏱️  Tempo Tradução: 45 ms

📊 Resultado Final:
+------------------------------------------------------------------------------+
| 🗣️  Original (en): Hello, how are you doing today?                          |
| 🌍 Traduzido (pt): Olá, como você está hoje?                                |
+------------------------------------------------------------------------------+

⏱️  Tempos:
   STT: 847 ms
   Tradução: 45 ms
   ━━━━━━━━━━━━━━━━━━━━━━
   TOTAL: 892 ms

🎯 Latência EXCELENTE! (< 1.5s) ✨
```

---

## 🧪 Testes Individuais

### Verificar BlackHole
```bash
./build/bin/test_list_devices
```

### Testar Captura de Áudio
```bash
./build/bin/test_audio_listener
```

### Testar Tradução
```bash
# Certifique-se que o servidor de tradução está rodando!
./build/bin/test_translation
```

### Testar TTS (Text-to-Speech)
```bash
./build/bin/test_tts_class
```

---

## ❓ Troubleshooting

### ❌ "BlackHole não encontrado"

**Solução**:
```bash
# Instalar BlackHole
brew install blackhole-2ch

# Verificar instalação
./build/bin/test_list_devices
```

### ❌ "Servidor STT não respondeu"

**Causa**: Servidor não está rodando

**Solução**:
```bash
# Terminal separado
source venv/bin/activate
python3 scripts/stt_server.py
```

### ❌ "Servidor de tradução não respondeu"

**Causa**: Servidor não está rodando ou ainda carregando pacotes

**Solução**:
```bash
# Terminal separado
source venv/bin/activate
python3 scripts/translation_server.py

# Aguarde ver: ✅ Argos Translate inicializado!
```

### ❌ "Nível de áudio muito baixo"

**Causas possíveis**:
1. Multi-Output Device não configurado
2. Aplicativo não está usando Multi-Output
3. Volume do sistema muito baixo

**Solução**:
1. Verifique em **Preferências do Sistema → Som → Saída**
2. Deve estar selecionado o **Multi-Output Device**
3. Aumente o volume do sistema
4. Reproduza algo (música, vídeo)

### ❌ "Não estou ouvindo o áudio original"

**Causa**: Saída configurada apenas para BlackHole

**Solução**: Configure o **Multi-Output Device** (veja seção Setup Inicial)

### ❌ Porta já está em uso

```bash
# Matar processo na porta 8765 (STT)
lsof -ti:8765 | xargs kill -9

# Matar processo na porta 8766 (Tradução)
lsof -ti:8766 | xargs kill -9
```

---

## 🎛️ Configurações Avançadas

### Mudar Direção da Tradução

Por padrão: **en→pt** (Inglês para Português)

Para mudar para **pt→en** (Português para Inglês):

**Edite** `tests/test_full_pipeline.cpp`, linha 48:
```cpp
std::string currentDirection = "pt-en";  // Mudar para "pt-en"
```

Depois recompile:
```bash
cd build && cmake --build . -j && cd ..
```

### Ajustar Duração do Batch

Padrão: 3 segundos

**Edite** `tests/test_full_pipeline.cpp`, linha 36:
```cpp
constexpr float BATCH_DURATION = 3.0f;  // Alterar aqui
```

---

## 📁 Estrutura do Projeto

```
final-project/
├── README.md                    ← Você está aqui!
├── README_TESTES.md             ← Testes detalhados
├── PROJETO_COMPLETO.md          ← Documentação técnica
│
├── design/                      ← Headers (interfaces)
├── src/                         ← Implementações C++
├── scripts/                     ← Servidores Python
│   ├── stt_server.py           ← Servidor STT (porta 8765)
│   ├── translation_server.py   ← Servidor Tradução (porta 8766)
│   └── requirements.txt
│
├── tests/                       ← Executáveis de teste
│   └── test_full_pipeline      ← Principal
│
├── docs/                        ← Documentação adicional
└── build/                       ← Binários compilados
```

---

## 🔗 Arquitetura do Sistema

```
┌──────────────────────────────────────────────────────────┐
│  1. Captura de Áudio                                      │
│  BlackHole → AudioListener (16kHz mono, ring buffer)     │
└────────────────────────┬─────────────────────────────────┘
                         │ batch (3 segundos)
                         ▼
┌──────────────────────────────────────────────────────────┐
│  2. Speech-to-Text (STT)                                  │
│  faster-whisper (Python HTTP) → texto em inglês          │
└────────────────────────┬─────────────────────────────────┘
                         │ texto
                         ▼
┌──────────────────────────────────────────────────────────┐
│  3. Tradução                                              │
│  Argos Translate (Python HTTP) → texto em português      │
└────────────────────────┬─────────────────────────────────┘
                         │ texto traduzido
                         ▼
┌──────────────────────────────────────────────────────────┐
│  4. Exibição                                              │
│  Terminal (ou futuramente: TTS para áudio)               │
└──────────────────────────────────────────────────────────┘
```

---

## 📊 Performance Esperada

| Métrica | Valor | Status |
|---------|-------|--------|
| **Latência STT** | 700-1200ms | ✅ |
| **Latência Tradução** | 10-80ms | ✅ |
| **Latência Total** | < 1.5s | ✅ |
| **Uso de CPU** | 30-50% | ✅ |
| **Uso de RAM** | ~700MB | ✅ |

---

## 📚 Documentação Adicional

- [`README_TESTES.md`](README_TESTES.md) - Guia de todos os testes
- [`PROJETO_COMPLETO.md`](PROJETO_COMPLETO.md) - Documentação técnica completa
- [`docs/audio_capture_setup.md`](docs/audio_capture_setup.md) - Setup detalhado do BlackHole
- [`docs/stt_setup.md`](docs/stt_setup.md) - Setup detalhado do STT
- [`scope.md`](scope.md) - Especificação original do projeto

---

## 🤝 Créditos

**Projeto Final - Programação Orientada a Objetos**

**Tecnologias**:
- C++17
- PortAudio (captura de áudio)
- faster-whisper (STT)
- Argos Translate (tradução)
- macOS say (TTS)
- BlackHole (loopback device)

---

## 📝 Licença

Projeto acadêmico - 2025

---

## 🆘 Suporte

Se encontrar problemas:

1. Verifique a seção **Troubleshooting** acima
2. Execute `./build/bin/test_list_devices` para verificar BlackHole
3. Teste cada componente individualmente
4. Consulte a documentação em `docs/`

**Dica**: Use sempre o **Multi-Output Device** para ouvir E capturar!

---

**🎉 Sistema pronto para uso! Boa tradução! 🇬🇧→🇧🇷**

