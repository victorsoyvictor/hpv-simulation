#include "VaccinationPolicy.h"
#include "../Biblioteca/DiskIO.h"
#include "../Biblioteca/Utiles.h"

// ---------------------------------------------------------------------------
// PoliticaDanes
// ---------------------------------------------------------------------------
// The 146-value Danish monthly coverage schedule (identical for boys and girls):
// 60 months at 0.80 (5yr) -> 1 month 0.35 -> 25 months 0.10 (~2yr) ->
// 60-month ramp up to 0.70, then held at 0.70 for any later turn.
static const BASE_TYPE k_danish[146] = {
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8, 0.8,
    0.35, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1,
    0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1,
    0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.11, 0.12, 0.13, 0.14,
    0.15, 0.16, 0.17, 0.18, 0.19, 0.2, 0.21, 0.22, 0.23, 0.24,
    0.25, 0.26, 0.27, 0.28, 0.29, 0.3, 0.31, 0.32, 0.33, 0.34,
    0.35, 0.36, 0.37, 0.38, 0.39, 0.4, 0.41, 0.42, 0.43, 0.44,
    0.45, 0.46, 0.47, 0.48, 0.49, 0.5, 0.51, 0.52, 0.53, 0.54,
    0.55, 0.56, 0.57, 0.58, 0.59, 0.6, 0.61, 0.62, 0.63, 0.64,
    0.65, 0.66, 0.67, 0.68, 0.69, 0.7 };

static const BASE_TYPE k_danish_post = 0.7; // coverage held constant after the array

PoliticaDanes::PoliticaDanes(unsigned int mes_vacunacion_ini, bool vacuna_ninios)
    : m_mes_ini(mes_vacunacion_ini), m_vacuna_ninios(vacuna_ninios),
      m_cov(k_danish, k_danish + 146)
{
}

BASE_TYPE PoliticaDanes::cobertura(unsigned int turno) const
{
    if (turno < m_mes_ini)
        return 0.0;
    unsigned int idx = turno - m_mes_ini;
    if (idx < m_cov.size())
        return m_cov[idx];
    return k_danish_post;
}

BASE_TYPE PoliticaDanes::coberturaNinia(unsigned int turno) const
{
    return cobertura(turno);
}

BASE_TYPE PoliticaDanes::coberturaNinio(unsigned int turno) const
{
    return m_vacuna_ninios ? cobertura(turno) : 0.0;
}

// ---------------------------------------------------------------------------
// PoliticaResiliencia
// ---------------------------------------------------------------------------
static bool cargaCov(const std::string& nombre, std::vector<BASE_TYPE>& out)
{
    CArchivoTexto archivo;
    if (archivo.AbreArchivoLectura(nombre) == false)
        return false;
    out.clear();
    string buffer;
    // NOTE: CArchivoTexto::LeeLinea returns true even at EOF (yielding an empty buffer),
    // so we stop on the first empty line. The .cov files hold ~1200 monthly values, one
    // per line, with no blank lines. Cap defensively against a pathological file.
    while (out.size() < 100000 && archivo.LeeLinea(buffer))
    {
        if (buffer.empty())
            break;
        out.push_back(texto_a_TipoBase(buffer));
    }
    archivo.CierraArchivo();
    return !out.empty();
}

bool PoliticaResiliencia::Carga(int caso, const std::string& dir)
{
    string base = dir;
    if (!base.empty() && base[base.size() - 1] != '/')
        base += "/";
    string sufijo = entero_a_texto(caso);
    bool ok = cargaCov(base + "Caso_" + sufijo + "_girls.cov", m_cv_ninias);
    ok = cargaCov(base + "Caso_" + sufijo + "_boys.cov", m_cv_ninios) && ok;
    return ok;
}

BASE_TYPE PoliticaResiliencia::indexa(const std::vector<BASE_TYPE>& v,
                                      unsigned int turno, unsigned int mes_ini)
{
    if (v.empty() || turno < mes_ini)
        return 0.0;
    unsigned int idx = turno - mes_ini;
    if (idx >= v.size())
        idx = (unsigned int)v.size() - 1; // clamp: coverage held after the file ends
    return v[idx];
}

BASE_TYPE PoliticaResiliencia::coberturaNinia(unsigned int turno) const
{
    return indexa(m_cv_ninias, turno, m_mes_ini);
}

BASE_TYPE PoliticaResiliencia::coberturaNinio(unsigned int turno) const
{
    return indexa(m_cv_ninios, turno, m_mes_ini);
}
