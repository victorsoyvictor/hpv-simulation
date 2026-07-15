// Pure unit tests for the vaccination policies (the axis every scenario differs on).
#include "VaccinationPolicy.h"
#include <gtest/gtest.h>

static const double TOL = 1e-9;

TEST(Baseline, ConstantCoveragePermanentProtection)
{
    PoliticaBaseline p(0.7, 0.0);
    EXPECT_NEAR((double)p.coberturaNinia(0), 0.7, TOL);
    EXPECT_NEAR((double)p.coberturaNinia(5000), 0.7, TOL);
    EXPECT_NEAR((double)p.coberturaNinio(0), 0.0, TOL);
    EXPECT_EQ(p.duracionProteccionMeses(), UINT_MAX); // permanent
}

TEST(Caida, SameCoverageButFiniteProtection)
{
    PoliticaCaida p(0.7, 0.0, 360);
    EXPECT_NEAR((double)p.coberturaNinia(0), 0.7, TOL);
    EXPECT_EQ(p.duracionProteccionMeses(), 360u); // 30 yr -> lost at edad_meses 168+360=528 (age 44)

    PoliticaCaida p20(0.7, 0.0, 240);
    EXPECT_EQ(p20.duracionProteccionMeses(), 240u); // 20 yr variant -> age 34
}

TEST(Danes, ScareCurveAtBoundaries)
{
    const unsigned int ini = 100;
    PoliticaDanes p(ini, /*vacuna_ninios=*/false);

    EXPECT_NEAR((double)p.coberturaNinia(ini - 1), 0.0, TOL); // before program starts
    EXPECT_NEAR((double)p.coberturaNinia(ini + 0), 0.8, TOL); // idx 0: plateau
    EXPECT_NEAR((double)p.coberturaNinia(ini + 59), 0.8, TOL);// idx 59: last 0.8
    EXPECT_NEAR((double)p.coberturaNinia(ini + 60), 0.35, TOL);// idx 60: the dip step
    EXPECT_NEAR((double)p.coberturaNinia(ini + 61), 0.1, TOL); // idx 61: bottom
    EXPECT_NEAR((double)p.coberturaNinia(ini + 85), 0.1, TOL); // idx 85: last 0.1
    EXPECT_NEAR((double)p.coberturaNinia(ini + 86), 0.11, TOL);// idx 86: ramp begins
    EXPECT_NEAR((double)p.coberturaNinia(ini + 145), 0.7, TOL);// idx 145: recovered
    EXPECT_NEAR((double)p.coberturaNinia(ini + 146), 0.7, TOL);// past array -> held at 0.7
    EXPECT_NEAR((double)p.coberturaNinia(ini + 999), 0.7, TOL);
}

TEST(Danes, BoysOffByDefaultOnWhenRequested)
{
    const unsigned int ini = 100;
    PoliticaDanes girlsOnly(ini, false);
    EXPECT_NEAR((double)girlsOnly.coberturaNinio(ini + 0), 0.0, TOL);

    PoliticaDanes both(ini, true);
    EXPECT_NEAR((double)both.coberturaNinio(ini + 0), 0.8, TOL);
    EXPECT_NEAR((double)both.coberturaNinio(ini + 60), 0.35, TOL);
}

TEST(Resiliencia, LoadsCovAndIndexesFromMesIni)
{
    const unsigned int ini = 800;
    PoliticaResiliencia p(ini);
    ASSERT_TRUE(p.Carga(2, HPV_DATA_DIR)) << "Caso_2_{boys,girls}.cov must exist in " << HPV_DATA_DIR;

    EXPECT_NEAR((double)p.coberturaNinia(ini - 1), 0.0, TOL); // before program: 0
    // Caso_2 girls file begins at 0.7 (constant girls coverage in the base case).
    EXPECT_NEAR((double)p.coberturaNinia(ini + 0), 0.7, TOL);
    // Far past the file end -> clamped to the last value (coverage held), never OOB.
    EXPECT_GE((double)p.coberturaNinia(ini + 100000), 0.0);
}

TEST(Resiliencia, BadCaseFailsCleanly)
{
    PoliticaResiliencia p(800);
    EXPECT_FALSE(p.Carga(9, HPV_DATA_DIR)); // no Caso_9 files
}
