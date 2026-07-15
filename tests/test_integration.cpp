// End-to-end smoke test on a small network: no crash, population conserved, .sol
// produced with a CRC line, and byte-identical output across two same-seed runs.
#include "Problema.h"
#include "VaccinationPolicy.h"
#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <string>

static std::string inputPath() { return std::string(HPV_DATA_DIR) + "/small.pro"; }

static std::string slurp(const std::string& path)
{
    std::ifstream f(path.c_str());
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

TEST(Integration, RunsAndConservesPopulation)
{
    CProblema p;
    if (!p.LeeProblema(inputPath(), "integ_a.sol"))
        GTEST_SKIP() << "sample input not available";

    PoliticaBaseline pol(p.m_cv_ninias, p.m_cv_ninios);
    p.SetPolicy(&pol);
    p.Simula();

    // Every simulated node is aged 14..65, so H+M summed over all edades == node count,
    // every turn (small.pro has no aging: turnos < m_dinamica_ini).
    ASSERT_EQ(p.m_contabilidad.size(), p.m_turnos_a_simular + 1);
    for (unsigned int turno = 0; turno <= p.m_turnos_a_simular; turno++)
    {
        unsigned long total = 0;
        for (unsigned int e = 0; e < 52; e++)
            total += p.m_contabilidad[turno].poblacion_por_edad_H[e]
                   + p.m_contabilidad[turno].poblacion_por_edad_M[e];
        EXPECT_EQ(total, (unsigned long)p.m_numero_de_nodos) << "turno " << turno;
    }
}

TEST(Integration, ProducesSolWithCrc)
{
    CProblema p;
    if (!p.LeeProblema(inputPath(), "integ_a.sol"))
        GTEST_SKIP() << "sample input not available";
    PoliticaBaseline pol(p.m_cv_ninias, p.m_cv_ninios);
    p.SetPolicy(&pol);
    p.Simula();

    std::string sol = slurp("integ_a.sol");
    ASSERT_FALSE(sol.empty());
    EXPECT_NE(sol.find("problema={"), std::string::npos);
    EXPECT_NE(sol.find("auxiliares={"), std::string::npos);
    // A CRC (8 hex chars) is appended at the very end.
    std::string tail = sol.substr(sol.size() >= 8 ? sol.size() - 8 : 0);
    for (char ch : tail)
        EXPECT_TRUE(isxdigit((unsigned char)ch)) << "non-hex CRC tail: '" << tail << "'";
}

TEST(Integration, DeterministicAcrossRuns)
{
    for (const char* out : {"integ_1.sol", "integ_2.sol"})
    {
        CProblema p;
        if (!p.LeeProblema(inputPath(), out))
            GTEST_SKIP() << "sample input not available";
        PoliticaBaseline pol(p.m_cv_ninias, p.m_cv_ninios);
        p.SetPolicy(&pol);
        p.Simula();
    }
    EXPECT_EQ(slurp("integ_1.sol"), slurp("integ_2.sol"));
}
