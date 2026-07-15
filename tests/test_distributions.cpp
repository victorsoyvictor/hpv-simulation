// Statistical tests for the random samplers. The TAUS88 generator is deterministic
// given a seed, so these are reproducible.
#include "Problema.h"
#include <gtest/gtest.h>

class Distribuciones : public ::testing::Test {
protected:
    CProblema p;
    void SetUp() override { p.m_dado.Inicia(1234567); }
};

TEST_F(Distribuciones, EsHombreMatchesThreshold)
{
    const int N = 200000;
    int hombres = 0;
    for (int i = 0; i < N; i++)
        if (p.EsHombre()) hombres++;
    double frac = (double)hombres / N;
    // Cumulative threshold in the code is 0.5071510541347615.
    EXPECT_NEAR(frac, 0.50715, 0.01);
}

TEST_F(Distribuciones, EdadesInValidRange)
{
    for (int i = 0; i < 50000; i++)
    {
        int eh = p.EdadHombres();
        int em = p.EdadMujeres();
        EXPECT_GE(eh, 14); EXPECT_LE(eh, 65);
        EXPECT_GE(em, 14); EXPECT_LE(em, 65);
    }
}

TEST_F(Distribuciones, GruposDeEdadCubrenTresValores)
{
    bool seen[4] = {false, false, false, false};
    for (int i = 0; i < 20000; i++)
        seen[p.GrupoEdadHombres()] = true;
    EXPECT_TRUE(seen[1] && seen[2] && seen[3]);
    EXPECT_FALSE(seen[0]); // groups are 1..3
}

TEST_F(Distribuciones, ParejasInDocumentedBuckets)
{
    // Returns 0,1,2, a draw in [3,4], a draw in [5,9], or 10 (">=10").
    for (int i = 0; i < 50000; i++)
    {
        int ph = p.ParejasHombres(25);
        int pm = p.ParejasMujeres(25);
        EXPECT_GE(ph, 0); EXPECT_LE(ph, 10);
        EXPECT_GE(pm, 0); EXPECT_LE(pm, 10);
    }
}

TEST_F(Distribuciones, ParejasHomosexualesPorGrupoEdad)
{
    // Deterministic step function of age (no randomness): spot-check the bands.
    EXPECT_EQ(p.ParejasHombresHomosexuales(14), 18);
    EXPECT_EQ(p.ParejasHombresHomosexuales(22), 25);
    EXPECT_EQ(p.ParejasHombresHomosexuales(27), 33);
    EXPECT_EQ(p.ParejasHombresHomosexuales(35), 45);
    EXPECT_EQ(p.ParejasHombresHomosexuales(45), 59);
    EXPECT_EQ(p.ParejasHombresHomosexuales(55), 50);
    EXPECT_EQ(p.ParejasHombresHomosexuales(62), 56);
}
