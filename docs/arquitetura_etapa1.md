# Arquitetura do Sistema - Tradutor de Voz
## Etapa 1 - Projeto Final POO

### 1. Visão Geral do Sistema

O sistema de tradução de voz é composto por sete classes principais que trabalham em conjunto para capturar áudio do microfone, converter para texto, traduzir e reproduzir o áudio traduzido em tempo real através de processamento por batches.

### 2. Arquitetura das Classes

#### 2.1 Classe `AudioListener`
**Responsabilidade:** Gerenciar a captura de áudio do microfone em tempo real e organizar em batches.

**Atributos:**
- `_dispositivoAudio`: Ponteiro para o dispositivo de áudio
- `_estaCapturando`: Flag indicando se a captura está ativa
- `_bufferAudio`: Buffer para armazenar dados de áudio capturados
- `_taxaAmostragem`: Taxa de amostragem do áudio (Hz)
- `_canais`: Número de canais de áudio
- `_tamanhoBuffer`: Tamanho do buffer em samples
- `_callback`: Função callback para notificar novos dados

**Métodos Públicos:**
- `AudioListener()`: Construtor padrão
- `AudioListener(taxaAmostragem, canais, tamanhoBuffer)`: Construtor parametrizado
- `~AudioListener()`: Destrutor virtual
- `bool iniciarCaptura()`: Inicia a captura de áudio
- `void pararCaptura()`: Para a captura de áudio
- `std::vector<float> obterAudio()`: Retorna o áudio capturado
- `bool estaCapturando()`: Verifica se está capturando
- `void setCallback()`: Define callback para novos dados

**Métodos Privados:**
- `bool configurarDispositivo()`: Configura o dispositivo de áudio
- `void callbackAudioInterno()`: Callback interno para dados de áudio

#### 2.2 Classe `SpeechToText`
**Responsabilidade:** Converter batches de áudio capturado em texto usando APIs de reconhecimento de fala.

**Atributos:**
- `_apiKey`: Chave da API de STT
- `_idioma`: Idioma para reconhecimento
- `_confiabilidadeMinima`: Limite mínimo de confiabilidade
- `_ultimaConfiabilidade`: Última confiabilidade obtida
- `_httpClient`: Cliente HTTP para chamadas de API

**Métodos Públicos:**
- `SpeechToText(apiKey)`: Construtor com chave de API
- `~SpeechToText()`: Destrutor virtual
- `std::string converter(audio)`: Converte batch de áudio em texto
- `void setIdioma(idioma)`: Define idioma de reconhecimento
- `std::string getIdioma()`: Obtém idioma atual
- `void setConfiabilidadeMinima()`: Define confiabilidade mínima
- `double obterUltimaConfiabilidade()`: Retorna última confiabilidade
- `bool testarConexaoAPI()`: Testa conectividade com API

**Métodos Privados:**
- `std::string chamarAPISTT()`: Faz chamada para API
- `bool validarAudio()`: Valida dados de áudio
- `std::string formatarAudioParaAPI()`: Formata áudio para API
- `std::string extrairTextoResposta()`: Extrai texto da resposta JSON

#### 2.3 Classe `Translator`
**Responsabilidade:** Traduzir texto entre diferentes idiomas com cache para otimização.

**Atributos:**
- `_idiomaOrigem`: Idioma do texto de entrada
- `_idiomaDestino`: Idioma de saída da tradução
- `_apiKey`: Chave da API de tradução
- `_httpClient`: Cliente HTTP para chamadas de API
- `_cache`: Cache de traduções recentes
- `_maxCacheSize`: Tamanho máximo do cache

**Métodos Públicos:**
- `Translator(origem, destino)`: Construtor com idiomas
- `Translator(origem, destino, apiKey)`: Construtor com API key
- `~Translator()`: Destrutor virtual
- `std::string traduzir(texto)`: Traduz o texto
- `void setIdiomaOrigem(idioma)`: Define idioma origem
- `void setIdiomaDestino(idioma)`: Define idioma destino
- `std::string getIdiomaOrigem()`: Obtém idioma origem
- `std::string getIdiomaDestino()`: Obtém idioma destino
- `void inverterIdiomas()`: Inverte idiomas de tradução
- `bool testarConexaoAPI()`: Testa conectividade
- `std::vector<std::string> obterIdiomasSuportados()`: Lista idiomas disponíveis

**Métodos Privados:**
- `std::string chamarAPITraducao()`: Chama API de tradução
- `bool validarTexto()`: Valida texto de entrada
- `std::string extrairTraducaoResposta()`: Extrai tradução da resposta
- `std::string gerarChaveCache()`: Gera chave para cache
- `void limparCache()`: Limpa cache quando necessário

#### 2.4 Classe `TextToSpeech`
**Responsabilidade:** Converter texto traduzido em áudio sintetizado e reproduzir diretamente.

**Atributos:**
- `_apiKey`: Chave da API de TTS
- `_tipoVoz`: Tipo de voz selecionado (enum TipoVoz)
- `_velocidade`: Velocidade da fala
- `_idioma`: Idioma para síntese
- `_httpClient`: Cliente HTTP para APIs
- `_dispositivoSaida`: Dispositivo de saída de áudio direto

**Métodos Públicos:**
- `TextToSpeech(apiKey)`: Construtor com chave de API
- `TextToSpeech(apiKey, idioma, tipoVoz)`: Construtor parametrizado
- `~TextToSpeech()`: Destrutor virtual
- `void converterEReproduzir(texto)`: Converte texto e reproduz imediatamente
- `std::vector<float> converter(texto)`: Converte texto em áudio (sem reproduzir)
- `void setTipoVoz(tipo)`: Define tipo de voz
- `void setVelocidade(velocidade)`: Define velocidade da fala
- `void setIdioma(idioma)`: Define idioma para síntese
- `bool testarConexaoAPI()`: Testa conectividade
- `bool reproduzirAudioDireto()`: Reproduz áudio diretamente

**Métodos Privados:**
- `std::vector<uint8_t> chamarAPITTS()`: Chama API TTS
- `bool validarTexto()`: Valida texto para síntese
- `std::vector<float> converterParaFloat()`: Converte dados binários para float
- `std::string tipoVozParaString()`: Converte enum para string
- `bool configurarDispositivoSaida()`: Configura dispositivo de áudio

#### 2.5 Classe `TradutorVoz` (Controladora Principal)
**Responsabilidade:** Orquestrar todo o processo de tradução em tempo real, coordenando o processamento por batches.

**Atributos:**
- `_audioListener`: Instância para captura de áudio
- `_speechToText`: Instância para conversão áudio→texto
- `_translator`: Instância para tradução
- `_textToSpeech`: Instância para conversão texto→áudio e reprodução
- `_configuracao`: Configurações do sistema (ConfiguracaoSistema)
- `_historico`: Histórico de traduções (vector<EntradaHistorico>)
- `_sistemaInicializado`: Flag atômica de inicialização
- `_traducaoAtiva`: Flag atômica indicando se tradução está ativa
- `_threadProcessamento`: Thread para processamento em tempo real
- `_batchAtual`: Batch atual de áudio sendo coletado
- `_mutexBatch`: Mutex para acesso ao batch
- `_mutexHistorico`: Mutex para histórico

**Métodos Públicos:**
- `TradutorVoz()`: Construtor padrão
- `TradutorVoz(config)`: Construtor com configuração
- `~TradutorVoz()`: Destrutor
- `bool inicializar()`: Inicializa todos os componentes
- `void iniciarTraducaoTempoReal()`: Inicia processo contínuo em tempo real
- `void pararTraducaoTempoReal()`: Para o processo de tradução
- `void configurarIdiomas()`: Configura idiomas de origem e destino
- `void inverterIdiomas()`: Inverte idiomas de tradução
- `std::vector<EntradaHistorico> obterHistorico()`: Retorna histórico
- `bool estaPronto()`: Verifica se sistema está pronto
- `bool estaRodando()`: Verifica se tradução está ativa
- `std::string obterStatusSistema()`: Status detalhado de componentes
- `void setDuracaoBatch()`: Define duração dos batches
- `float getDuracaoBatch()`: Obtém duração atual dos batches

**Métodos Privados:**
- `bool validarConfiguracao()`: Valida configurações do sistema
- `void salvarHistorico()`: Salva nova entrada no histórico
- `void onNovoAudioCapturado()`: Callback para novo áudio (tempo real)
- `void processarBatchAudio()`: Processa batch completo (STT→Tradução→TTS)
- `void loopProcessamentoContinuo()`: Thread principal de processamento
- `void reproduzirAudioTraduzido()`: Reproduz áudio sintetizado

#### 2.6 Classes de Apoio

**HttpClient:** Cliente HTTP para comunicação com APIs externas
**Exceptions:** Hierarquia de exceções específicas (TradutorException, AudioException, STTException, TranslationException, TTSException, ConfigurationException, NetworkException, APIException)

### 3. Diagrama UML das Classes (Simplificado)

```
┌─────────────────────┐    ┌─────────────────────┐    ┌─────────────────────┐
│    AudioListener    │    │    SpeechToText     │    │     Translator      │
├─────────────────────┤    ├─────────────────────┤    ├─────────────────────┤
│ - _dispositivoAudio │    │ - _apiKey           │    │ - _idiomaOrigem     │
│ - _estaCapturando   │    │ - _idioma           │    │ - _idiomaDestino    │
│ - _bufferAudio      │    │ - _confiabilidade   │    │ - _apiKey           │
│ - _taxaAmostragem   │    │ - _httpClient       │    │ - _cache            │
├─────────────────────┤    ├─────────────────────┤    ├─────────────────────┤
│ + iniciarCaptura()  │    │ + converter()       │    │ + traduzir()        │
│ + pararCaptura()    │    │ + setIdioma()       │    │ + setIdiomaOrigem() │
│ + obterAudio()      │    │ + obterConfiabi...()│    │ + setIdiomaDestino()│
│ + setCallback()     │    │ + testarConexaoAPI()│    │ + inverterIdiomas() │
└─────────────────────┘    └─────────────────────┘    └─────────────────────┘
           │                           │                           │
           │                           │                           │
           └───────────────────────────┼───────────────────────────┘
                                       │
                          ┌─────────────────────────────────────┐
                          │           TradutorVoz               │
                          ├─────────────────────────────────────┤
                          │ - _audioListener                    │
                          │ - _speechToText                     │
                          │ - _translator                       │
                          │ - _textToSpeech                     │
                          │ - _threadProcessamento              │
                          │ - _batchAtual                       │
                          ├─────────────────────────────────────┤
                          │ + iniciarTraducaoTempoReal()        │
                          │ + pararTraducaoTempoReal()          │
                          │ + configurarIdiomas()               │
                          │ + setDuracaoBatch()                 │
                          │ - onNovoAudioCapturado()            │
                          │ - processarBatchAudio()             │
                          │ - loopProcessamentoContinuo()       │
                          └─────────────────────────────────────┘
                                       │
                          ┌─────────────────────┐
                          │    TextToSpeech     │
                          ├─────────────────────┤
                          │ - _apiKey           │
                          │ - _tipoVoz          │
                          │ - _velocidade       │
                          │ - _idioma           │
                          │ - _dispositivoSaida │
                          ├─────────────────────┤
                          │ + converterERepro...│
                          │ + converter()       │
                          │ + setTipoVoz()      │
                          │ + setVelocidade()   │
                          │ + reproduzirAudio...│
                          └─────────────────────┘
```

### 4. Fluxo de Execução em Tempo Real

#### 4.1 Processo Contínuo por Batches
1. **Inicialização:** `TradutorVoz` cria e configura todas as instâncias
2. **Captura Contínua:** `AudioListener` captura áudio do microfone continuamente
3. **Processamento por Batch:** A cada X segundos (configurável):
   - `SpeechToText` converte batch de áudio em texto
   - `Translator` traduz o texto para o idioma alvo
   - `TextToSpeech` converte texto traduzido em áudio e reproduz imediatamente
4. **Histórico:** `TradutorVoz` salva a tradução no histórico
5. **Loop Infinito:** O processo continua indefinidamente até ser interrompido

#### 4.2 Timeline de Processamento
```
Tempo:    0s    3s    6s    9s    12s   15s
         ├─────┤─────┤─────┤─────┤─────┤
Captura: [Batch1][Batch2][Batch3][Batch4][Batch5]...
Processo:      └→STT→Trad→TTS→🔊
                    └→STT→Trad→TTS→🔊
                         └→STT→Trad→TTS→🔊
```


### 5. Tratamento de Exceções

#### 5.1 Hierarquia de Exceções
```cpp
TradutorException (classe base)
├── AudioException (erros de captura/reprodução)
├── STTException (erros de Speech-to-Text)
├── TranslationException (erros de tradução)
├── TTSException (erros de Text-to-Speech)
├── ConfigurationException (erros de configuração)
├── NetworkException (erros de conectividade)
└── APIException (erros de resposta HTTP)
```

#### 5.2 Pontos de Tratamento
- Falha na captura de áudio (microfone indisponível)
- Erro de conectividade com APIs externas
- Resposta inválida ou timeout das APIs
- Áudio com qualidade insuficiente para STT
- Texto não reconhecido ou vazio
- Configurações inválidas do sistema

---

**Data de Entrega:** 25 de Setembro de 2025  
**Aluno:** Pedro Henrique Kruta de Araújo Bispo  
**Disciplina:** Programação Orientada a Objetos  
**Instituição:** UFPB
**Etapa:** 1 - Definição da Arquitetura
