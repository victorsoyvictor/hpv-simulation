// Danes scenario: monthly coverage follows the Danish scare+recovery curve
// (0.8 -> 0.1 -> 0.7) starting at m_mes_vacunacion_ini. By default only girls are
// vaccinated; pass "boys" as the third argument to also vaccinate boys.
#include "Problema.h"
#include "VaccinationPolicy.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    std::string entrada = (argc >= 2) ? argv[1] : "problema.pro";
    std::string salida  = (argc >= 3) ? argv[2] : "";
    bool vacuna_ninios  = (argc >= 4) && (std::string(argv[3]) == "boys");

    CProblema problema;
    if (!problema.LeeProblema(entrada, salida))
    {
        std::cout << "Error reading input file: " << entrada << std::endl;
        return -1;
    }

    PoliticaDanes politica(problema.m_mes_vacunacion_ini, vacuna_ninios);
    problema.SetPolicy(&politica);
    problema.Simula();
    return 0;
}
