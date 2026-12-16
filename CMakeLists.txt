cmake_minimum_required(VERSION 4.0)

project(taller_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
include_directories(include/model)
include_directories(include/struct)
include_directories(include/utils)

add_executable(taller_3
        include/model/Articulo.hpp
        src/utils/Lector.cpp
        main.cpp
        include/utils/Lector.h
        include/struct/Grafo.h
        include/struct/Grafo.cpp
)

# Ruta de la carpeta data
target_compile_definitions(taller_3 PRIVATE
        DATA_DIR="${CMAKE_SOURCE_DIR}/data"
)