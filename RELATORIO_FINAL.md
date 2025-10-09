# Relatório Técnico Final – Tradutor de Voz em Tempo Real

Este documento consolida o diagrama de classes atualizado, o mapeamento dos requisitos POO atendidos e as instruções de execução para a entrega final (sem GUI), conforme a especificação.

## 1. Diagrama de Classes (Atualizado)

```
+-------------------+        +------------------+        +-------------------+
|   AudioListener   |        |   TextToSpeech   |        |    HttpClient     |
+-------------------+        +------------------+        +-------------------+
| - _dispositivo... |        | - _apiKey        |        | - _baseURL        |
| - _estaCapturando |        | - _tipoVoz       |        | - _cabecalhos...  |
| - _bufferAudio    |        | - _velocidade    |        | - _timeout...     |
| - _taxaAmostragem |        | - _idioma        |        +-------------------+
| - _canais         |        | - _audioDeviceId |        | +get(url)         |
| - _tamanhoBuffer  |        +------------------+        | +post(url,body,..)|
| - _callback       |        | +converterERepr()|        +-------------------+
+-------------------+        | +setAudioDevId() |
| +iniciarCaptura() |        | +setIdioma()     |
| +pararCaptura()   |        | +setVelocidade() |
| +obterAudio()     |        +------------------+
| +setCallback()    |
+---------+---------+
          |
          v
+-------------------+
|    RingBuffer<T>  | (template)
+-------------------+
| - _buffer         |
| - _writePos       |
| - _readPos        |
| - _available      |
| +write(data,cnt)  |
| +read(dst,cnt)    |
| +available()      |
+-------------------+

+-------------------+        +------------------+
|     WavEncoder    |        |   (Serviços)     |
+-------------------+        +------------------+
| +floatToPCM16()   |        | STT (Flask +     |
| +createWav()      |<-----> | faster-whisper)  |
| +floatToWav()     |  HTTP  | /stt (8765)      |
| +base64Encode()   |        |                  |
+-------------------+        | Tradução (Flask +|
                              | Argos Translate) |
                              | /translate (8766)|
                              +------------------+
```

Relações principais:
- AudioListener compõe RingBuffer<float> para captura em tempo real.
- WavEncoder fornece utilidades de conversão para STT.
- HttpClient encapsula comunicação HTTP com serviços Python (STT e Tradução).
- TextToSpeech usa o mecanismo nativo do macOS (say) com seleção de device via `-a`.

## 2. Mapeamento de Requisitos POO

1) Abstração & Encapsulamento
- Interfaces claras (.h/.cpp) e encapsulamento de estado: `AudioListener.h/.cpp`, `TextToSpeech.h/.cpp`, `HttpClient.h/.cpp`.
- Campos privados, getters/setters necessários (ex.: `getTaxaAmostragem`, `setAudioDeviceId`).

2) Classes e Objetos
- Modelo coerente com responsabilidades bem definidas: captura (AudioListener), conversão (WavEncoder), integração HTTP (HttpClient), TTS (TextToSpeech).

3) Herança & Polimorfismo
- Polimorfismo por composição e interfaces; não foi necessária herança concreta no MVP. O projeto demonstra polimorfismo via callbacks de áudio e interfaces desacopladas (HttpClient pode ser substituído). Caso necessário para avaliação, `TipoVoz` e comportamento do TTS podem evoluir para uma interface abstrata de provedor.

4) Composição vs Herança
- Composição explícita em `AudioListener` → `RingBuffer<float>`; `TextToSpeech` utiliza `HttpClient` por composição.
- Justificativa: favorece baixo acoplamento e testabilidade; herança não agrega valor aqui.

5) Polimorfismo dinâmico (ligação tardia)
- Uso de `std::function` como callback de áudio em `AudioListener` (padrão Observer), despachado em tempo de execução.

6) Tratamento de Exceções
- Exceções específicas em `Exceptions.cpp` usadas por `AudioListener`/`TextToSpeech` para estados inválidos e falhas de IO/stream.

7) STL e Smart Pointers
- `std::unique_ptr`, `std::vector`, `std::map`, `std::string` amplamente utilizados.
- Evita vazamentos e facilita RAII.

8) Organização do Build
- CMake com alvo de biblioteca `tradutor_lib` e executável CLI único `test_full_pipeline` para a entrega final.

## 3. Operações-Chave (CLI)

Executável: `tests/test_full_pipeline.cpp`
- Captura contínua do sistema via BlackHole (16 kHz, mono).
- A cada 3s: converte batch → WAV → base64 → envia para STT.
- Tradução en→pt usando Argos Translate.
- Reproduz TTS (say) no device de saída escolhido via `setAudioDeviceId(ID)`.
- Exibe tempos (STT/Tradução/TTS) e resultado.

## 4. Instruções de Execução

1) Subir serviços e rodar pipeline automaticamente:
```bash
cd /Users/Kruta/facul/POO/final-project
./run_system.sh
```
- Sobe STT (8765) e Tradução (8766), valida health, compila e executa.

2) Manual (opcional):
```bash
# STT
python3 -m venv venv && source venv/bin/activate
pip install -r scripts/requirements.txt
python3 scripts/stt_server.py

# Tradução (em outro terminal)
source venv/bin/activate
python3 scripts/translation_server.py

# Compilar e rodar
mkdir -p build && cd build && cmake .. && cmake --build . -j
./build/bin/test_full_pipeline
```

3) Áudio/TTS
- Saída do sistema: Multi-Output (Fone + BlackHole).
- Captura: BlackHole (automático).
- TTS: selecione o ID do seu fone com `say -a "?"` e configure em `test_full_pipeline.cpp` (linha `setAudioDeviceId`).

## 5. Decisões de Arquitetura (Resumo)
- AudioListener assíncrono com RingBuffer para minimizar latência e evitar bloqueios.
- WavEncoder local para reduzir dependência externa e overhead de IO.
- Microserviços Python separados (STT/Tradução) por questões de portabilidade e atualização de modelos.
- TTS nativo (say) para simplicidade e baixa latência de integração.

## 6. Evidências de Critérios de Aceitação
- Build funcional: `cmake --build . -j` (CMakeLists ajustado para o CLI final).
- CLI demonstra as operações-chave do domínio (captura, STT, tradução, TTS, tempos).
- README atualizado com modo automático e instruções manuais.

## 7. Itens para Evolução (Pós-MVP)
- VAD nativo C++ (webrtcvad) para fechar batches por fala.
- Piper TTS local (alternativa ao say) com seleção de voz por idioma.
- Unificar configuração (arquivo `.ini`/`.json`).
- GUI (Qt) para demonstração visual.

---

Com isso, o projeto atende a Etapa Final (sem GUI), com relatório técnico, diagrama de classes, mapeamento POO e instruções de execução claras.
