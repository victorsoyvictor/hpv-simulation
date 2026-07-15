cmake_minimum_required(VERSION 3.14)
project(modelosHPV CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Platform macro the legacy code keys on (definiciones.h TRUE/FALSE, SW_VERSION, ...).
# Matches the historical "Release Lin64 / MacOS64" builds.
add_compile_definitions(__UNIX__)

enable_testing()

# Shared utility library (aleatorio, grafo, DiskIO, ...).
add_subdirectory(Biblioteca)

# The single simulation core + vaccination-policy strategy.
add_subdirectory(core)

# One executable per thesis scenario; the scenario == its VaccinationPolicy.
add_subdirectory(scenarios/baseline)
add_subdirectory(scenarios/caida)
add_subdirectory(scenarios/danes)
add_subdirectory(scenarios/resiliencia)

# The scenario executables are shipped as the work-packet binary to the Sisifo
# distributed cluster (Ubuntu Server 16.04 / glibc 2.23, Sandy Bridge x86-64). Fully
# static linking makes each binary self-contained, so it runs on any client node
# regardless of the glibc/libstdc++ installed there. Enabled in CI; OFF for local dev
# (macOS has no static libc, so this is Linux-only on purpose).
option(HPV_STATIC_BINARIES "Statically link the scenario executables for the cluster" OFF)
if(HPV_STATIC_BINARIES)
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(FATAL_ERROR "HPV_STATIC_BINARIES is only supported on Linux (the cluster target)")
    endif()
    foreach(tgt hpv_baseline hpv_caida hpv_danes hpv_resiliencia)
        target_link_options(${tgt} PRIVATE -static -static-libgcc -static-libstdc++)
    endforeach()
endif()

# gtest suite.
option(BUILD_TESTS "Build the gtest suite" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
