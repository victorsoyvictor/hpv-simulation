# The one HPV simulation core, shared by every scenario. Scenario differences live
# entirely in the injected VaccinationPolicy.
add_library(hpvcore STATIC
    Persona.cpp
    Problema.cpp
    VaccinationPolicy.cpp
)

# Legacy Latin-1 sources: keep warnings quiet on the ported code.
target_compile_options(hpvcore PRIVATE -w)

target_include_directories(hpvcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hpvcore PUBLIC mylib)
