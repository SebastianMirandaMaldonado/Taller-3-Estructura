cmake_minimum_required(VERSION 3.16)

project(taller_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(taller_3
        main.cpp
        src/struct/Grafo.cpp
        src/model/Articulo.cpp
        src/utils/Lector.cpp
        include/model/Articulo.h
        include/struct/Grafo.h
        include/utils/Lector.h
)

# Ruta de la carpeta data
target_compile_definitions(taller_3 PRIVATE
        DATA_DIR="${CMAKE_SOURCE_DIR}/data"
)
if(MSVC)
    target_compile_options(taller_3 PRIVATE /O2)
else()
    target_compile_options(taller_3 PRIVATE -O2)
endif()