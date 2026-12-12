cmake_minimum_required(VERSION 3.16)

project(CriptoManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CriptoManager main.cpp
    cesar.h cesar.cpp
    gestorarchivos.h gestorarchivos.cpp
    cifradoxor.h cifradoxor.cpp
    interfaz.h interfaz.cpp
    cifradovigenere.h cifradovigenere.cpp
    conversorbinario.h conversorbinario.cpp
    gestorusuarios.h gestorusuarios.cpp
    historial.h historial.cpp
    operacion.h operacion.cpp
    reporte.h reporte.cpp
    usuario.h usuario.cpp
    utilidades.h utilidades.cpp
    colores.h
    colores.cpp)

target_link_options(CriptoManager PRIVATE -static)

include(GNUInstallDirs)
install(TARGETS CriptoManager
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
