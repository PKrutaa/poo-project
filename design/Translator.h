#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>

/**
 * @brief Classe responsável por traduzir texto entre diferentes idiomas
 * 
 * Esta classe abstrai a funcionalidade de tradução de texto, permitindo
 * diferentes implementações de APIs (Google Translate, Microsoft Translator, etc.)
 */
class Translator {
private:
    std::string _idiomaOrigem;                  ///< Idioma do texto de entrada
    std::string _idiomaDestino;                 ///< Idioma de saída da tradução
    std::string _apiKey;                        ///< Chave da API de tradução
    std::unique_ptr<class HttpClient> _httpClient; ///< Cliente HTTP para APIs
    std::map<std::string, std::string> _cache;  ///< Cache de traduções recentes
    int _maxCacheSize;                          ///< Tamanho máximo do cache
    
    /**
     * @brief Realiza chamada para API de tradução
     * @param texto Texto a ser traduzido
     * @return Resposta JSON da API
     */
    std::string chamarAPITraducao(const std::string& texto);
    
    /**
     * @brief Valida se o texto é válido para tradução
     * @param texto Texto para validar
     * @return true se texto é válido
     */
    bool validarTexto(const std::string& texto) const;
    
    /**
     * @brief Processa resposta JSON da API e extrai tradução
     * @param respostaJSON Resposta da API em formato JSON
     * @return Texto traduzido
     */
    std::string extrairTraducaoResposta(const std::string& respostaJSON);
    
    /**
     * @brief Gera chave única para cache baseada no texto e idiomas
     * @param texto Texto original
     * @return Chave para cache
     */
    std::string gerarChaveCache(const std::string& texto) const;
    
    /**
     * @brief Limpa entradas antigas do cache quando necessário
     */
    void limparCache();

public:
    /**
     * @brief Construtor com idiomas padrão
     * @param idiomaOrigem Código do idioma de origem (ex: "pt-BR")
     * @param idiomaDestino Código do idioma de destino (ex: "en-US")
     */
    Translator(const std::string& idiomaOrigem, const std::string& idiomaDestino);
    
    /**
     * @brief Construtor com API key personalizada
     * @param idiomaOrigem Código do idioma de origem
     * @param idiomaDestino Código do idioma de destino
     * @param apiKey Chave da API de tradução
     */
    Translator(const std::string& idiomaOrigem, const std::string& idiomaDestino, 
               const std::string& apiKey);
    
    /**
     * @brief Destrutor virtual
     */
    virtual ~Translator();
    
    /**
     * @brief Traduz texto do idioma origem para o idioma destino
     * @param texto Texto a ser traduzido
     * @return Texto traduzido
     * @throws TranslationException se houver erro na tradução
     */
    std::string traduzir(const std::string& texto);
    
    /**
     * @brief Define o idioma de origem
     * @param idioma Código do idioma (ex: "pt-BR", "en-US")
     */
    void setIdiomaOrigem(const std::string& idioma);
    
    /**
     * @brief Define o idioma de destino
     * @param idioma Código do idioma (ex: "pt-BR", "en-US")
     */
    void setIdiomaDestino(const std::string& idioma);
    
    /**
     * @brief Obtém o idioma de origem atual
     * @return Código do idioma de origem
     */
    std::string getIdiomaOrigem() const;
    
    /**
     * @brief Obtém o idioma de destino atual
     * @return Código do idioma de destino
     */
    std::string getIdiomaDestino() const;
    
    /**
     * @brief Inverte os idiomas (origem vira destino e vice-versa)
     */
    void inverterIdiomas();
    
    /**
     * @brief Verifica se a API está disponível e funcionando
     * @return true se API está acessível
     */
    bool testarConexaoAPI() const;
    
    /**
     * @brief Obtém lista de idiomas suportados pela API
     * @return Vector com códigos dos idiomas suportados
     */
    std::vector<std::string> obterIdiomasSuportados() const;
    
    /**
     * @brief Limpa o cache de traduções
     */
    void limparCacheTraducoes();
    
    /**
     * @brief Obtém estatísticas do cache
     * @return Pair com (entradas_cache, hits_cache)
     */
    std::pair<int, int> obterEstatisticasCache() const;
};
