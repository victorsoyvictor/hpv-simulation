// Caida scenario: constant coverage but vaccine protection is lost completely after a
// fixed number of months (thesis §6.3). Default 360 months == age 44 (30-year variant);
// pass a third argument to override (e.g. 240 == age 34, the 20-year variant).
#include "Problema.h"
#include "VaccinationPolicy.h"
#include <iostream>
#include <string>
#include <cstdlib>

int main(int argc, char* argv[])
{
    std::string entrada = (argc >= 2) ? argv[1] : "problema.pro";
    std::string salida  = (argc >= 3) ? argv[2] : "";
    unsigned int duracion = (argc >= 4) ? (unsigned int)std::atoi(argv[3]) : 360;

    CProblema problema;
    if (!problema.LeeProblema(entrada, salida))
    {
        std::cout << "Error reading input file: " << entrada << std::endl;
        return -1;
    }

    PoliticaCaida politica(problema.m_cv_ninias, problema.m_cv_ninios, duracion);
    problema.SetPolicy(&politica);
    problema.Simula();
    return 0;
}
