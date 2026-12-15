cmake_minimum_required(VERSION 4.0)
project(taller_3)

set(CMAKE_CXX_STANDARD 14)

include_directories(include)
include_directories(include/model)
include_directories(include/struct)
include_directories(include/utils)

add_executable(taller_3
        include/model/Articulo.hpp
        include/struct/Grafo.hpp
        include/utils/Lector.hpp
        src/utils/Lector.cpp
        main.cpp)
