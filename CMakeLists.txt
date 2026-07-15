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

# gtest suite.
option(BUILD_TESTS "Build the gtest suite" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
