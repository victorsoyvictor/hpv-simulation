// One regression test per bug fixed during the refactor.
#include "Problema.h"
#include <gtest/gtest.h>
#include <cstdio>
#include <string>

static const double TOL = 1e-9;

// Value-initialization: fresh CProblema has zeroed scalars (part of the m_tot_hombres fix).
TEST(BugFixes, MembersValueInitialized)
{
    CProblema p;
    EXPECT_EQ(p.m_tot_hombres, 0u);
    EXPECT_EQ(p.m_tot_homo, 0u);
    EXPECT_EQ(p.m_numero_de_nodos, 0u);
    EXPECT_NEAR((double)p.m_alpha_2, 0.0, TOL);
    EXPECT_EQ(p.m_policy, nullptr);
}

// PesoEdades: the middle age band used to be unreachable (only 19-20). For age 30 it must
// now use the 0.8*edadH formula, not the >=40 fallback.
TEST(BugFixes, PesoEdadesMiddleBandReachable)
{
    CProblema p;
    p.m_alpha_2 = 1.0; // otherwise the weight is scaled to 0
    // Fixed (middle band): abs(0.8*30 - 30 + 5.7) = 0.3. Old buggy fallback gave abs(30-30-1.8)=1.8.
    EXPECT_NEAR((double)p.PesoEdades(30, 30), 0.3, 1e-6);
    // Young band still intact: abs(16 - 16 + 3) = 3.
    EXPECT_NEAR((double)p.PesoEdades(16, 16), 3.0, 1e-6);
    // Older band: abs(50 - 50 - 1.8) = 1.8.
    EXPECT_NEAR((double)p.PesoEdades(50, 50), 1.8, 1e-6);
}

// TiraRangoInt is inclusive on both ends; the fixed OOB site relied on this.
TEST(BugFixes, TiraRangoIntStaysInBounds)
{
    CProblema p;
    p.m_dado.Inicia(20240101);
    for (int i = 0; i < 100000; i++)
    {
        unsigned int v = p.m_dado.TiraRangoInt(0, 4);
        EXPECT_LE(v, 4u);
    }
}

// existe500Error used to fall off the end without returning on the success path.
TEST(BugFixes, Existe500ErrorReturnsTrue)
{
    CProblema p;
    p.m_identificador_de_prueba = "hpv_test_regr";
    EXPECT_TRUE(p.existe500Error());
    std::remove("hpv_test_regr_500.error");
}

// m_tot_hombres is reset at the top of GeneraRed, so two runs of the same seeded network
// yield the same count (previously it accumulated across realizations).
TEST(BugFixes, GeneraRedResetsMenCount)
{
    CProblema p;
    if (!p.LeeProblema(std::string(HPV_DATA_DIR) + "/small.pro", "regr.sol"))
        GTEST_SKIP() << "sample input not available";

    p.GeneraRed(p.m_numero_de_nodos);
    unsigned int men1 = p.m_tot_hombres;
    p.GeneraRed(p.m_numero_de_nodos);
    unsigned int men2 = p.m_tot_hombres;

    EXPECT_GT(men1, 0u);
    EXPECT_LT(men1, p.m_numero_de_nodos);
    EXPECT_EQ(men1, men2) << "count accumulated across runs (reset missing)";
}
