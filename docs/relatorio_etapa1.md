# Relatório - Etapa 1: Arquitetura do Sistema
## Projeto Final - Disciplina de Programação Orientada a Objetos

### Informações do Projeto
- **Projeto:** Sistema Tradutor de Voz
- **Disciplina:** Programação Orientada a Objetos
- **Instituição:** Universidade Federal de Mato Grosso
- **Aluno:** Pedro Henrique Kruta de Araújo Bispo
- **Data:** 25 de Setembro de 2025
- **Etapa:** 1 - Definição da Arquitetura

---

## 1. Objetivo do Sistema

O sistema Tradutor de Voz tem como objetivo principal capturar áudio falado em tempo real, converter para texto, traduzir para outro idioma e reproduzir o resultado através de síntese de fala. O sistema deve ser modular, extensível e seguir rigorosamente os princípios da Programação Orientada a Objetos.

## 2. Arquitetura Proposta

### 2.1 Visão Geral
A arquitetura segue uma abordagem modular onde cada componente tem uma responsabilidade específica e bem definida. O sistema é composto por 7 classes principais organizadas em camadas:

1. **Camada de Interface:** `TradutorVoz` (Controladora)
2. **Camada de Processamento:** `AudioListener`, `SpeechToText`, `Translator`, `TextToSpeech`
3. **Camada de Infraestrutura:** `HttpClient`
4. **Camada de Exceções:** Hierarquia de exceções específicas

### 2.2 Classes Principais

#### 2.2.1 TradutorVoz (Classe Controladora)
**Responsabilidade:** Orquestrar todo o fluxo de tradução em tempo real
- **Funcionalidades:** Coordenação, configuração, histórico, processamento por batches
- **Threading:** Gerencia processamento assíncrono e contínuo

#### 2.2.2 AudioListener
**Responsabilidade:** Captura de áudio do microfone continuamente
- **Tecnologia:** PortAudio
- **Funcionalidades:** Captura contínua, organização em batches, callback de dados

#### 2.2.3 SpeechToText
**Responsabilidade:** Conversão de batches de áudio para texto
- **Tecnologia:** Google Speech API
- **Funcionalidades:** STT com confiabilidade, validação de áudio

#### 2.2.4 Translator
**Responsabilidade:** Tradução entre idiomas
- **Tecnologia:** Google Translate API
- **Funcionalidades:** Cache de traduções, suporte múltiplos idiomas

#### 2.2.5 TextToSpeech
**Responsabilidade:** Síntese de fala e reprodução direta
- **Tecnologia:** Google TTS API + PortAudio
- **Funcionalidades:** Diferentes vozes, reprodução imediata, controle de velocidade

#### 2.2.6 Classes de Apoio
- **HttpClient:** Comunicação HTTP com APIs externas
- **Exceptions:** Hierarquia de exceções específicas

## 3. Aplicação dos Conceitos de POO

### 3.1 Encapsulamento
- ✅ Todos os atributos são privados
- ✅ Acesso controlado através de métodos get/set
- ✅ Validação de dados nos métodos públicos
- ✅ Detalhes de implementação ocultos

### 3.2 Herança
- ✅ Hierarquia de exceções derivadas de `TradutorException`
- ✅ Especialização de tipos de erro específicos
- ✅ Destrutor virtual nas classes base

### 3.3 Polimorfismo
- ✅ Métodos virtuais para permitir extensibilidade
- ✅ Diferentes implementações de APIs podem ser substituídas
- ✅ Interfaces consistentes entre componentes

### 3.4 Abstração
- ✅ Interfaces claras e bem definidas
- ✅ Separação de responsabilidades
- ✅ Ocultação de complexidade através do Facade Pattern

## 4. Fluxo de Dados

### 4.1 Processo Principal (Tempo Real por Batches)
```
[Microfone] → [AudioListener] → [Batch 3s] → [SpeechToText] → [Translator] → [TextToSpeech] → [Alto-falante]
```

### 4.2 Fluxo Detalhado
1. `AudioListener` captura áudio continuamente em tempo real
2. A cada X segundos, um batch completo é formado
3. `SpeechToText` converte batch de áudio em texto
4. `Translator` traduz texto para idioma alvo imediatamente
5. `TextToSpeech` gera áudio sintetizado e reproduz diretamente
6. `TradutorVoz` salva no histórico
7. Processo continua indefinidamente para próximo batch

## 5. Tratamento de Erros

### 5.1 Estratégia de Exceções
- **TradutorException:** Classe base para todas as exceções
- **Exceções Específicas:** AudioException, STTException, TranslationException, TTSException
- **Códigos de Erro:** Cada tipo tem códigos únicos para debugging

### 5.2 Pontos de Falha Considerados
- Falha na captura de áudio (microfone indisponível)
- Erro de conectividade com APIs
- Resposta inválida das APIs
- Áudio com qualidade insuficiente
- Texto não reconhecido ou vazio

## 6. Considerações de Performance

### 6.1 Threading
- Captura de áudio em thread separada
- Processamento de STT/Tradução/TTS em pipeline de tempo real
- Sincronização thread-safe para batches de áudio

### 6.2 Otimizações
- Cache de traduções frequentes
- Buffer circular para áudio contínuo
- Validação prévia de dados antes de chamadas de API
- Processamento assíncrono por batches

## 7. Extensibilidade

### 7.1 Novos Provedores de API
- Interfaces abstratas permitem adicionar novos provedores
- Configuração por arquivo permite trocar APIs facilmente
- Estrutura permite implementação de novos algoritmos

### 7.2 Novos Idiomas
- Sistema preparado para qualquer idioma suportado pelas APIs
- Configuração dinâmica de idiomas
- Validação automática de idiomas suportados

## 8. Configuração e Deployment

### 8.1 Dependências
- **PortAudio:** Captura/reprodução de áudio multiplataforma
- **libcurl:** Requisições HTTP robustas
- **nlohmann/json:** Parsing JSON type-safe
- **CMake:** Build system multiplataforma

### 8.2 Configuração
- Arquivo JSON para chaves de API
- Configurações persistentes do usuário
- Logs para debugging e monitoramento

## 9. Riscos e Mitigações

### 9.1 Riscos Identificados
- **Dependência de APIs externas:** Mitigação com fallbacks e cache
- **Latência de rede:** Mitigação com processamento assíncrono
- **Qualidade de áudio:** Mitigação com validação e filtros

### 9.2 Plano de Contingência
- APIs backup para cada serviço
- Modo offline com bibliotecas locais (futuro)
- Testes automatizados para validação contínua

## 10. Conclusão

A arquitetura proposta atende aos requisitos do projeto e demonstra aplicação sólida dos conceitos de POO. A estrutura modular permite desenvolvimento incremental e facilita manutenção futura. O sistema foi projetado especificamente para processamento em tempo real por batches.

O sistema está preparado para a implementação da Etapa 2, com interfaces bem definidas e separação clara de responsabilidades, focado no fluxo contínuo de tradução em tempo real.

---

**Nome:** Pedro Henrique Kruta de Araújo Bispo  
**Data de Entrega:** 25 de Setembro de 2025  
