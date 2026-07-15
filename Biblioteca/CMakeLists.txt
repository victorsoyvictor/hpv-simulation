cmake_minimum_required(VERSION 3.14)

# Shared utility library used by the simulation core and all scenarios.
add_library(mylib STATIC
    Reloj.cpp
    aleatorio.cpp
    Utiles.cpp
    DiskIO.cpp
    grafo.cpp
    trace.cpp
    Random/ran088.cpp
    Random/ranclass.cpp
    Random/md5.cpp
)

# Legacy sources are Latin-1 with accented comments; silence the noise, keep building.
# NOTE: intentionally NOT exposing Biblioteca on the include path. All consumers reach
# these headers via file-relative "../Biblioteca/..." includes; putting Biblioteca on -I
# would shadow the system <math.h> with the local Math.h on case-insensitive filesystems.
target_compile_options(mylib PRIVATE -w)
