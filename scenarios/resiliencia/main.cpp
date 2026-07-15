// Resiliencia scenario: monthly coverage read from Caso_<caso>_{boys,girls}.cov.
// Usage: resiliencia <input.pro> [output.sol] [caso=2] [data_dir=.]
#include "Problema.h"
#include "VaccinationPolicy.h"
#include <iostream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[])
{
    std::string entrada = (argc >= 2) ? argv[1] : "problema.pro";
    std::string salida  = (argc >= 3) ? argv[2] : "";
    int caso            = (argc >= 4) ? std::atoi(argv[3]) : 2;
    std::string dir     = (argc >= 5) ? argv[4] : ".";

    CProblema problema;
    if (!problema.LeeProblema(entrada, salida))
    {
        std::cout << "Error reading input file: " << entrada << std::endl;
        return -1;
    }

    PoliticaResiliencia politica(problema.m_mes_vacunacion_ini);
    if (!politica.Carga(caso, dir))
    {
        std::cout << "Error reading Caso_" << caso << "_{boys,girls}.cov from " << dir << std::endl;
        return -1;
    }
    problema.SetPolicy(&politica);
    problema.Simula();
    return 0;
}
