#include "../design/Exceptions.h"

TradutorException::TradutorException(const std::string& mensagem, int codigo)
    : _mensagem(mensagem), _codigoErro(codigo) {}

const char* TradutorException::what() const noexcept { return _mensagem.c_str(); }
int TradutorException::obterCodigoErro() const noexcept { return _codigoErro; }

AudioException::AudioException(const std::string& mensagem, int codigo)
    : TradutorException(mensagem, codigo) {}

STTException::STTException(const std::string& mensagem, int codigo)
    : TradutorException(mensagem, codigo) {}

TranslationException::TranslationException(const std::string& mensagem, int codigo)
    : TradutorException(mensagem, codigo) {}

TTSException::TTSException(const std::string& mensagem, int codigo)
    : TradutorException(mensagem, codigo) {}

ConfigurationException::ConfigurationException(const std::string& mensagem, int codigo)
    : TradutorException(mensagem, codigo) {}

APIException::APIException(const std::string& mensagem, int codigoHTTP, int codigo)
    : TradutorException(mensagem, codigo), _codigoHTTP(codigoHTTP) {}

int APIException::obterCodigoHTTP() const noexcept { return _codigoHTTP; }



