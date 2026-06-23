cmake_minimum_required(VERSION 3.20)
project(ProyectoFinal2026_los5demonios)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ProyectoFinal2026_los5demonios
        Main.cpp
        Main.h
        juego/juego.cpp
        juego/juego.h
        dados/dados.cpp
        dados/dados.h
        pantallas/pantallas.cpp
        pantallas/pantallas.h
        estadisticas/estadisticas.cpp
        estadisticas/estadisticas.h
)

target_link_options(ProyectoFinal2026_los5demonios PRIVATE -static -static-libgcc -static-libstdc++)
