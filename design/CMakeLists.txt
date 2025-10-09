cmake_minimum_required(VERSION 3.16)
project(TradutorVoz VERSION 1.0.0 LANGUAGES CXX)

# Configurações do C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Configurações de compilação
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Flags de compilação
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")

# Diretórios
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Incluir diretórios
include_directories(${PROJECT_SOURCE_DIR}/design)

# Encontrar bibliotecas necessárias
find_package(PkgConfig REQUIRED)

# PortAudio para captura/reprodução de áudio
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)

# libcurl para requisições HTTP
find_package(CURL REQUIRED)

# nlohmann/json para parsing JSON
find_package(nlohmann_json 3.2.0 REQUIRED)

# pthread para threading
find_package(Threads REQUIRED)

# Arquivos fonte
set(SOURCES
    ../src/AudioListener.cpp
    ../src/SpeechToText.cpp
    ../src/Translator.cpp
    ../src/TextToSpeech.cpp
    ../src/TradutorVoz.cpp
    ../src/HttpClient.cpp
    ../src/Exceptions.cpp
    ../src/WavEncoder.cpp
)

# Arquivos header
set(HEADERS
    AudioListener.h
    SpeechToText.h
    Translator.h
    TextToSpeech.h
    TradutorVoz.h
    HttpClient.h
    Exceptions.h
)

# Criar biblioteca estática
add_library(tradutor_lib STATIC ${SOURCES} ${HEADERS})

# Linkear bibliotecas
target_link_libraries(tradutor_lib 
    PUBLIC
        ${PORTAUDIO_LIBRARIES}
        CURL::libcurl
        nlohmann_json::nlohmann_json
        Threads::Threads
)

# Incluir diretórios das bibliotecas
target_include_directories(tradutor_lib PUBLIC
    ${PORTAUDIO_INCLUDE_DIRS}
)

# Bibliotecas: diretórios de link do PortAudio via pkg-config
if (PORTAUDIO_LIBRARY_DIRS)
    target_link_directories(tradutor_lib PUBLIC ${PORTAUDIO_LIBRARY_DIRS})
endif()

# Flags específicas do PortAudio
target_compile_options(tradutor_lib PRIVATE ${PORTAUDIO_CFLAGS_OTHER})

## Executável principal é criado no CMake raiz

# Executável para testes (quando implementar)
option(BUILD_TESTS "Build test executable" OFF)
if(BUILD_TESTS)
    find_package(GTest REQUIRED)
    
    set(TEST_SOURCES
        tests/test_audio_listener.cpp
        tests/test_speech_to_text.cpp
        tests/test_translator.cpp
        tests/test_text_to_speech.cpp
        tests/test_tradutor_voz.cpp
    )
    
    add_executable(tradutor_tests ${TEST_SOURCES})
    target_link_libraries(tradutor_tests 
        tradutor_lib
        GTest::gtest
        GTest::gtest_main
    )
    
    enable_testing()
    add_test(NAME AllTests COMMAND tradutor_tests)
endif()

# Configurações de instalação
install(TARGETS tradutor_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY design/
    DESTINATION include/tradutor_voz
    FILES_MATCHING PATTERN "*.h"
)

# Documentação com Doxygen (opcional)
option(BUILD_DOCS "Build documentation with Doxygen" OFF)
if(BUILD_DOCS)
    find_package(Doxygen)
    if(DOXYGEN_FOUND)
        configure_file(${CMAKE_CURRENT_SOURCE_DIR}/docs/Doxyfile.in 
                      ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
        add_custom_target(docs
            ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
        )
    endif()
endif()

# Configurações específicas por plataforma
if(WIN32)
    target_compile_definitions(tradutor_lib PRIVATE WIN32_LEAN_AND_MEAN)
elseif(APPLE)
    target_link_libraries(tradutor_lib PUBLIC "-framework CoreAudio" "-framework AudioUnit")
elseif(UNIX)
    target_link_libraries(tradutor_lib PUBLIC asound)
endif()

# Mensagens de informação
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Install prefix: ${CMAKE_INSTALL_PREFIX}")
