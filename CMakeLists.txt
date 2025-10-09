# CMakeLists.txt principal - Tradutor de Voz
# Este arquivo referencia a configuração principal em design/

cmake_minimum_required(VERSION 3.16)

project(TradutorVoz LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

add_subdirectory(design)
add_subdirectory(tests)

add_executable(tradutor_cli src/main_cli.cpp)
target_link_libraries(tradutor_cli PRIVATE tradutor_lib)

message(STATUS "=== Projeto Tradutor de Voz - POO 2025 ===")
message(STATUS "Use: mkdir build && cd build && cmake .. && cmake --build . -j")
message(STATUS "Test: ./build/bin/test_audio_capture")
message(STATUS "==============================================")