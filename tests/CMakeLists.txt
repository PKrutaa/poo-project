cmake_minimum_required(VERSION 3.16)

# Apenas o executável principal da entrega 2
add_executable(test_full_pipeline test_full_pipeline.cpp)
target_link_libraries(test_full_pipeline PRIVATE tradutor_lib)

message(STATUS "Entrega 2: test_full_pipeline configurado")

