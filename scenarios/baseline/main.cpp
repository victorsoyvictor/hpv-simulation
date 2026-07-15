// Baseline scenario: constant coverage, permanent protection (thesis "base case").
#include "Problema.h"
#include "VaccinationPolicy.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    std::string entrada = (argc >= 2) ? argv[1] : "problema.pro";
    std::string salida  = (argc >= 3) ? argv[2] : "";

    CProblema problema;
    if (!problema.LeeProblema(entrada, salida))
    {
        std::cout << "Error reading input file: " << entrada << std::endl;
        return -1;
    }

    PoliticaBaseline politica(problema.m_cv_ninias, problema.m_cv_ninios);
    problema.SetPolicy(&politica);
    problema.Simula();
    return 0;
}
