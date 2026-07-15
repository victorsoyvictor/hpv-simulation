#pragma once
// VaccinationPolicy: the single axis along which the thesis scenarios differ.
// Each scenario (baseline / caida / danes / resiliencia) is one implementation of
// this Strategy; the simulation core (CProblema) holds a pointer to one of them and
// asks it, every turn, what the coverage is and how long protection lasts.
#include "../Biblioteca/definiciones.h"
#include <string>
#include <vector>
#include <climits>

class VaccinationPolicy
{
public:
    virtual ~VaccinationPolicy() = default;
    // Coverage in [0,1] applied to 14-year-old girls / boys at a given simulation turn.
    virtual BASE_TYPE coberturaNinia(unsigned int turno) const = 0;
    virtual BASE_TYPE coberturaNinio(unsigned int turno) const = 0;
    // Months of full protection after vaccination; UINT_MAX == permanent (no waning).
    virtual unsigned int duracionProteccionMeses() const { return UINT_MAX; }
};

// Baseline / "base case": constant coverage, permanent protection.
class PoliticaBaseline : public VaccinationPolicy
{
public:
    PoliticaBaseline(BASE_TYPE cv_ninias, BASE_TYPE cv_ninios)
        : m_cv_ninias(cv_ninias), m_cv_ninios(cv_ninios) {}
    BASE_TYPE coberturaNinia(unsigned int) const override { return m_cv_ninias; }
    BASE_TYPE coberturaNinio(unsigned int) const override { return m_cv_ninios; }
protected:
    BASE_TYPE m_cv_ninias;
    BASE_TYPE m_cv_ninios;
};

// Caida: same coverage as baseline, but protection is lost after a fixed number of
// months (thesis §6.3: complete 100%->0% step drop). Vaccination happens at age 14
// (edad_meses 168), so duracion 360 == age 44 (30-yr variant), 240 == age 34 (20-yr).
class PoliticaCaida : public PoliticaBaseline
{
public:
    PoliticaCaida(BASE_TYPE cv_ninias, BASE_TYPE cv_ninios, unsigned int duracion_meses = 360)
        : PoliticaBaseline(cv_ninias, cv_ninios), m_duracion(duracion_meses) {}
    unsigned int duracionProteccionMeses() const override { return m_duracion; }
private:
    unsigned int m_duracion;
};

// Danes: monthly coverage following the Danish scare+recovery curve
// (0.8 for 5yr -> drop to 0.1 for 2yr -> ramp to 0.7), indexed by turno-mes_ini,
// held at 0.7 afterwards. Boys are vaccinated only if vacuna_ninios is set.
class PoliticaDanes : public VaccinationPolicy
{
public:
    explicit PoliticaDanes(unsigned int mes_vacunacion_ini, bool vacuna_ninios = false);
    BASE_TYPE coberturaNinia(unsigned int turno) const override;
    BASE_TYPE coberturaNinio(unsigned int turno) const override;
private:
    BASE_TYPE cobertura(unsigned int turno) const;
    unsigned int m_mes_ini;
    bool m_vacuna_ninios;
    std::vector<BASE_TYPE> m_cov;   // 146 monthly values
};

// Resiliencia: monthly coverage read from Caso_N_{boys,girls}.cov, indexed by
// turno-mes_ini and clamped to the last value afterwards.
class PoliticaResiliencia : public VaccinationPolicy
{
public:
    explicit PoliticaResiliencia(unsigned int mes_vacunacion_ini) : m_mes_ini(mes_vacunacion_ini) {}
    // Loads Caso_<caso>_boys.cov / Caso_<caso>_girls.cov from dir. Returns false on error.
    bool Carga(int caso, const std::string& dir = "");
    BASE_TYPE coberturaNinia(unsigned int turno) const override;
    BASE_TYPE coberturaNinio(unsigned int turno) const override;
private:
    static BASE_TYPE indexa(const std::vector<BASE_TYPE>& v, unsigned int turno, unsigned int mes_ini);
    unsigned int m_mes_ini;
    std::vector<BASE_TYPE> m_cv_ninias;
    std::vector<BASE_TYPE> m_cv_ninios;
};
