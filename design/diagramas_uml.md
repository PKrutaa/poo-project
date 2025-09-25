# Diagramas UML - Sistema Tradutor de Voz

## Diagrama de Classes Completo

```mermaid
classDiagram
    class TradutorException {
        #string _mensagem
        #int _codigoErro
        +TradutorException(mensagem, codigo)
        +what() const char*
        +obterCodigoErro() int
    }
    
    class AudioException {
        +AudioException(mensagem, codigo)
    }
    
    class STTException {
        +STTException(mensagem, codigo)
    }
    
    class TranslationException {
        +TranslationException(mensagem, codigo)
    }
    
    class TTSException {
        +TTSException(mensagem, codigo)
    }
    
    class ConfigurationException {
        +ConfigurationException(mensagem, codigo)
    }
    
    class AudioListener {
        -void* _dispositivoAudio
        -bool _estaCapturando
        -vector~float~ _bufferAudio
        -int _taxaAmostragem
        -int _canais
        -int _tamanhoBuffer
        -function~void~ _callback
        
        -configurarDispositivo() bool
        -callbackAudioInterno(dados, tamanho) void
        
        +AudioListener()
        +AudioListener(taxa, canais, buffer)
        +~AudioListener()
        +iniciarCaptura() bool
        +pararCaptura() void
        +obterAudio() vector~float~
        +estaCapturando() bool
        +setCallback(callback) void
        +getTaxaAmostragem() int
        +getCanais() int
    }
    
    class SpeechToText {
        -string _apiKey
        -string _idioma
        -double _confiabilidadeMinima
        -double _ultimaConfiabilidade
        -unique_ptr~HttpClient~ _httpClient
        
        -chamarAPISTT(audio) string
        -validarAudio(audio) bool
        -formatarAudioParaAPI(audio) string
        -extrairTextoResposta(json) string
        
        +SpeechToText(apiKey)
        +~SpeechToText()
        +converter(audio) string
        +setIdioma(idioma) void
        +getIdioma() string
        +setConfiabilidadeMinima(conf) void
        +obterUltimaConfiabilidade() double
        +testarConexaoAPI() bool
    }
    
    class Translator {
        -string _idiomaOrigem
        -string _idiomaDestino
        -string _apiKey
        -unique_ptr~HttpClient~ _httpClient
        -map~string,string~ _cache
        -int _maxCacheSize
        
        -chamarAPITraducao(texto) string
        -validarTexto(texto) bool
        -extrairTraducaoResposta(json) string
        -gerarChaveCache(texto) string
        -limparCache() void
        
        +Translator(origem, destino)
        +Translator(origem, destino, apiKey)
        +~Translator()
        +traduzir(texto) string
        +setIdiomaOrigem(idioma) void
        +setIdiomaDestino(idioma) void
        +getIdiomaOrigem() string
        +getIdiomaDestino() string
        +inverterIdiomas() void
        +testarConexaoAPI() bool
        +obterIdiomasSuportados() vector~string~
    }
    
    class TextToSpeech {
        -string _apiKey
        -TipoVoz _tipoVoz
        -float _velocidade
        -float _volume
        -string _idioma
        -unique_ptr~HttpClient~ _httpClient
        -unique_ptr~AudioPlayer~ _audioPlayer
        
        -chamarAPITTS(texto) vector~uint8_t~
        -validarTexto(texto) bool
        -converterParaFloat(binarios) vector~float~
        -tipoVozParaString(tipo) string
        
        +TextToSpeech(apiKey)
        +TextToSpeech(apiKey, idioma, tipo)
        +~TextToSpeech()
        +converter(texto) vector~float~
        +falar(texto) void
        +setTipoVoz(tipo) void
        +setVelocidade(velocidade) void
        +setVolume(volume) void
        +setIdioma(idioma) void
        +getTipoVoz() TipoVoz
        +getVelocidade() float
        +getVolume() float
        +getIdioma() string
        +testarConexaoAPI() bool
    }
    
    class TipoVoz {
        <<enumeration>>
        MASCULINA
        FEMININA
        INFANTIL
        ROBOTICA
    }
    
    class ConfiguracaoSistema {
        +string idiomaOrigem
        +string idiomaDestino
        +TipoVoz tipoVoz
        +float velocidadeFala
        +float volumeAudio
        +double confiabilidadeMinima
        +bool salvarHistorico
        +int maxHistorico
    }
    
    class EntradaHistorico {
        +string textoOriginal
        +string textoTraduzido
        +string idiomaOrigem
        +string idiomaDestino
        +double confiabilidade
        +time_t timestamp
    }
    
    class TradutorVoz {
        -unique_ptr~AudioListener~ _audioListener
        -unique_ptr~SpeechToText~ _speechToText
        -unique_ptr~Translator~ _translator
        -unique_ptr~TextToSpeech~ _textToSpeech
        -ConfiguracaoSistema _configuracao
        -vector~EntradaHistorico~ _historico
        -bool _sistemaInicializado
        -bool _traducaoAtiva
        -queue~vector~float~~ _filaAudio
        -mutex _mutexFila
        -mutex _mutexHistorico
        
        -validarConfiguracao() bool
        -salvarHistorico(original, traduzido, conf) void
        -onNovoAudio(audio) void
        -processarFilaAudio() void
        -carregarConfiguracoes(caminho) bool
        -salvarConfiguracoes(caminho) bool
        
        +TradutorVoz()
        +TradutorVoz(config)
        +~TradutorVoz()
        +inicializar() bool
        +iniciarTraducao() void
        +pararTraducao() void
        +executarTraducaoUnica() string
        +configurarIdiomas(origem, destino) void
        +inverterIdiomas() void
        +obterHistorico() vector~EntradaHistorico~
        +limparHistorico() void
        +obterConfiguracoes() ConfiguracaoSistema
        +atualizarConfiguracoes(config) bool
        +estaPronto() bool
        +estaRodando() bool
        +obterStatusSistema() string
        +testarConectividade() bool
    }
    
    class HttpClient {
        -string _baseURL
        -map~string,string~ _cabecalhosPadrao
        -int _timeoutSegundos
        
        -montarURL(endpoint, params) string
        -prepararCabecalhos(cabecalhos) void*
        
        +HttpClient()
        +HttpClient(baseURL)
        +~HttpClient()
        +get(endpoint, params, headers) RespostaHTTP
        +post(endpoint, dados, headers) RespostaHTTP
        +uploadArquivo(endpoint, dados, nome, tipo, headers) RespostaHTTP
        +setBaseURL(url) void
        +setCabecalhoPadrao(chave, valor) void
        +setTimeout(segundos) void
        +testarConectividade(endpoint) bool
        +getBaseURL() string
    }
    
    class AudioPlayer {
        -void* _dispositivoSaida
        -EstadoPlayer _estado
        -vector~float~ _bufferAudio
        -int _posicaoAtual
        -float _volume
        -int _taxaAmostragem
        -int _canais
        
        -configurarDispositivoSaida() bool
        -callbackReproducao(saida, tamanho) void
        -aplicarVolume(dados) void
        
        +AudioPlayer()
        +AudioPlayer(taxa, canais)
        +~AudioPlayer()
        +reproduzir(audio) bool
        +parar() void
        +pausar() void
        +retomar() void
        +obterEstado() EstadoPlayer
        +setVolume(volume) void
        +getVolume() float
        +estaReproduzindo() bool
        +obterPosicaoSegundos() float
        +obterDuracaoTotal() float
    }
    
    class EstadoPlayer {
        <<enumeration>>
        PARADO
        REPRODUZINDO
        PAUSADO
        ERRO
    }
    
    class RespostaHTTP {
        +int codigoStatus
        +string corpo
        +map~string,string~ cabecalhos
        +bool sucesso
    }
    
    %% Relacionamentos de Herança
    TradutorException <|-- AudioException
    TradutorException <|-- STTException
    TradutorException <|-- TranslationException
    TradutorException <|-- TTSException
    TradutorException <|-- ConfigurationException
    
    %% Relacionamentos de Composição
    TradutorVoz *-- AudioListener : contém
    TradutorVoz *-- SpeechToText : contém
    TradutorVoz *-- Translator : contém
    TradutorVoz *-- TextToSpeech : contém
    TradutorVoz *-- ConfiguracaoSistema : usa
    TradutorVoz *-- EntradaHistorico : coleta
    
    SpeechToText *-- HttpClient : usa
    Translator *-- HttpClient : usa
    TextToSpeech *-- HttpClient : usa
    TextToSpeech *-- AudioPlayer : usa
    
    %% Relacionamentos de Dependência
    HttpClient ..> RespostaHTTP : retorna
    TextToSpeech ..> TipoVoz : usa
    AudioPlayer ..> EstadoPlayer : usa
```

## Diagrama de Sequência - Processo de Tradução

```mermaid
sequenceDiagram
    participant Usuario
    participant TradutorVoz
    participant AudioListener
    participant SpeechToText
    participant Translator
    participant TextToSpeech
    participant AudioPlayer
    
    Usuario->>TradutorVoz: inicializar()
    TradutorVoz->>AudioListener: new AudioListener()
    TradutorVoz->>SpeechToText: new SpeechToText(apiKey)
    TradutorVoz->>Translator: new Translator(pt-BR, en-US)
    TradutorVoz->>TextToSpeech: new TextToSpeech(apiKey)
    TradutorVoz-->>Usuario: true (sistema pronto)
    
    Usuario->>TradutorVoz: iniciarTraducao()
    TradutorVoz->>AudioListener: iniciarCaptura()
    AudioListener-->>TradutorVoz: callback com áudio
    
    loop Processo Contínuo
        TradutorVoz->>SpeechToText: converter(audio)
        SpeechToText-->>TradutorVoz: texto reconhecido
        
        TradutorVoz->>Translator: traduzir(texto)
        Translator-->>TradutorVoz: texto traduzido
        
        TradutorVoz->>TextToSpeech: converter(textoTraduzido)
        TextToSpeech->>AudioPlayer: reproduzir(audioSintetizado)
        AudioPlayer-->>Usuario: áudio traduzido reproduzido
        
        TradutorVoz->>TradutorVoz: salvarHistorico()
    end
    
    Usuario->>TradutorVoz: pararTraducao()
    TradutorVoz->>AudioListener: pararCaptura()
```

## Diagrama de Estados - TradutorVoz

```mermaid
stateDiagram-v2
    [*] --> NaoInicializado
    
    NaoInicializado --> Inicializando : inicializar()
    Inicializando --> Pronto : sucesso
    Inicializando --> Erro : falha
    
    Pronto --> Traduzindo : iniciarTraducao()
    Traduzindo --> Pronto : pararTraducao()
    Traduzindo --> ProcessandoAudio : novo áudio
    
    ProcessandoAudio --> ConvertendoSTT : áudio válido
    ConvertendoSTT --> Traduzindo_Texto : texto reconhecido
    Traduzindo_Texto --> SintetizandoTTS : tradução completa
    SintetizandoTTS --> ReproduzindoAudio : áudio sintetizado
    ReproduzindoAudio --> Traduzindo : reprodução completa
    
    ProcessandoAudio --> Traduzindo : áudio inválido
    ConvertendoSTT --> Traduzindo : STT falhou
    Traduzindo_Texto --> Traduzindo : tradução falhou
    SintetizandoTTS --> Traduzindo : TTS falhou
    
    Erro --> NaoInicializado : reinicializar()
    Pronto --> NaoInicializado : finalizar()
    Traduzindo --> NaoInicializado : finalizar()
```

## Diagrama de Componentes

```mermaid
graph TB
    subgraph "Interface do Usuário"
        UI[Interface Principal]
        CLI[Interface CLI]
        GUI[Interface Gráfica]
    end
    
    subgraph "Camada de Controle"
        TC[TradutorVoz]
        CF[ConfiguracaoSistema]
        HI[Histórico]
    end
    
    subgraph "Camada de Processamento"
        AL[AudioListener]
        STT[SpeechToText]
        TR[Translator]
        TTS[TextToSpeech]
        AP[AudioPlayer]
    end
    
    subgraph "Camada de Comunicação"
        HC[HttpClient]
        API1[Google Speech API]
        API2[Google Translate API]
        API3[Google TTS API]
    end
    
    subgraph "Camada de Sistema"
        PA[PortAudio]
        OS[Sistema Operacional]
        NET[Rede]
    end
    
    UI --> TC
    CLI --> TC
    GUI --> TC
    
    TC --> AL
    TC --> STT
    TC --> TR
    TC --> TTS
    TC --> CF
    TC --> HI
    
    AL --> PA
    STT --> HC
    TR --> HC
    TTS --> HC
    TTS --> AP
    AP --> PA
    
    HC --> API1
    HC --> API2
    HC --> API3
    HC --> NET
    
    PA --> OS
    NET --> OS
```

## Diagrama de Casos de Uso

```mermaid
graph LR
    subgraph "Sistema Tradutor de Voz"
        UC1[Traduzir Fala em Tempo Real]
        UC2[Configurar Idiomas]
        UC3[Ajustar Configurações de Áudio]
        UC4[Visualizar Histórico]
        UC5[Testar Conectividade]
        UC6[Executar Tradução Única]
        UC7[Inverter Idiomas]
        UC8[Limpar Histórico]
    end
    
    Usuario --> UC1
    Usuario --> UC2
    Usuario --> UC3
    Usuario --> UC4
    Usuario --> UC5
    Usuario --> UC6
    Usuario --> UC7
    Usuario --> UC8
    
    UC1 --> SistemaSTT[Sistema STT]
    UC1 --> SistemaTraducao[Sistema Tradução]
    UC1 --> SistemaTTS[Sistema TTS]
    
    UC5 --> APIExterna[APIs Externas]
    UC2 --> APIExterna
    UC6 --> SistemaSTT
    UC6 --> SistemaTraducao
    UC6 --> SistemaTTS
```

---

## Notas de Design

### Padrões Aplicados:

1. **Facade Pattern**: `TradutorVoz` fornece interface simplificada para sistema complexo
2. **Strategy Pattern**: Diferentes implementações de APIs podem ser trocadas
3. **Observer Pattern**: `AudioListener` notifica sobre novos dados de áudio
4. **Exception Handling**: Hierarquia de exceções específicas para cada componente

### Princípios SOLID:

- **SRP**: Cada classe tem uma responsabilidade única
- **OCP**: Sistema aberto para extensão (novas APIs) mas fechado para modificação
- **LSP**: Subclasses de exceções são substituíveis
- **ISP**: Interfaces específicas para cada funcionalidade
- **DIP**: Classes dependem de abstrações (ponteiros/interfaces) não de implementações

### Thread Safety:

- Uso de mutex para acesso concorrente ao histórico e fila de áudio
- Processamento assíncrono de áudio em threads separadas
- Sincronização adequada entre componentes
