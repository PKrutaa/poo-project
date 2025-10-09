#pragma once

#include <vector>
#include <mutex>
#include <cstring>
#include <algorithm>

/**
 * @brief Ring buffer thread-safe para dados de áudio (SPSC - Single Producer Single Consumer)
 * 
 * Implementação simples com mutex para sincronização entre produtor (callback PortAudio)
 * e consumidor (thread de processamento).
 * 
 * @tparam T Tipo de dado armazenado (geralmente float para áudio)
 */
template <typename T>
class RingBuffer {
private:
    std::vector<T> _buffer;          ///< Buffer circular
    size_t _capacity;                ///< Capacidade total do buffer
    size_t _writePos;                ///< Posição de escrita
    size_t _readPos;                 ///< Posição de leitura
    size_t _available;               ///< Número de elementos disponíveis para leitura
    mutable std::mutex _mutex;       ///< Mutex para sincronização
    
public:
    /**
     * @brief Construtor
     * @param capacity Capacidade do buffer em elementos
     */
    explicit RingBuffer(size_t capacity)
        : _buffer(capacity), _capacity(capacity), _writePos(0), _readPos(0), _available(0) {}
    
    /**
     * @brief Escreve dados no buffer (chamado pelo produtor)
     * @param data Ponteiro para os dados
     * @param count Número de elementos
     * @return Número de elementos realmente escritos
     */
    size_t write(const T* data, size_t count) {
        if (count == 0 || data == nullptr) return 0;
        
        std::lock_guard<std::mutex> lock(_mutex);
        
        // Limitar ao espaço disponível
        size_t space = _capacity - _available;
        size_t toWrite = std::min(count, space);
        
        if (toWrite == 0) {
            // Buffer cheio - pode logar warning aqui se necessário
            return 0;
        }
        
        // Escrever em duas partes se necessário (wraparound)
        size_t firstPart = std::min(toWrite, _capacity - _writePos);
        std::copy(data, data + firstPart, _buffer.begin() + _writePos);
        
        if (firstPart < toWrite) {
            // Wraparound
            std::copy(data + firstPart, data + toWrite, _buffer.begin());
        }
        
        _writePos = (_writePos + toWrite) % _capacity;
        _available += toWrite;
        
        return toWrite;
    }
    
    /**
     * @brief Lê dados do buffer (chamado pelo consumidor)
     * @param data Ponteiro para onde copiar os dados
     * @param count Número máximo de elementos a ler
     * @return Número de elementos realmente lidos
     */
    size_t read(T* data, size_t count) {
        if (count == 0 || data == nullptr) return 0;
        
        std::lock_guard<std::mutex> lock(_mutex);
        
        // Limitar ao que está disponível
        size_t toRead = std::min(count, _available);
        
        if (toRead == 0) {
            return 0;
        }
        
        // Ler em duas partes se necessário (wraparound)
        size_t firstPart = std::min(toRead, _capacity - _readPos);
        std::copy(_buffer.begin() + _readPos, _buffer.begin() + _readPos + firstPart, data);
        
        if (firstPart < toRead) {
            // Wraparound
            size_t secondPart = toRead - firstPart;
            std::copy(_buffer.begin(), _buffer.begin() + secondPart, data + firstPart);
        }
        
        _readPos = (_readPos + toRead) % _capacity;
        _available -= toRead;
        
        return toRead;
    }
    
    /**
     * @brief Retorna número de elementos disponíveis para leitura
     * @return Número de elementos
     */
    size_t available() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _available;
    }
    
    /**
     * @brief Retorna espaço livre no buffer
     * @return Número de elementos que podem ser escritos
     */
    size_t space() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _capacity - _available;
    }
    
    /**
     * @brief Limpa o buffer
     */
    void clear() {
        std::lock_guard<std::mutex> lock(_mutex);
        _writePos = 0;
        _readPos = 0;
        _available = 0;
    }
    
    /**
     * @brief Retorna a capacidade total do buffer
     * @return Capacidade em elementos
     */
    size_t capacity() const {
        return _capacity;
    }
    
    /**
     * @brief Verifica se o buffer está vazio
     * @return true se vazio
     */
    bool empty() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _available == 0;
    }
    
    /**
     * @brief Verifica se o buffer está cheio
     * @return true se cheio
     */
    bool full() const {
        std::lock_guard<std::mutex> lock(_mutex);
        return _available == _capacity;
    }
};

