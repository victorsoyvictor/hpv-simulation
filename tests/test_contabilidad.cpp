// Equivalence guard for the performance refactor: the single-pass Contabiliza() must
// produce exactly the same per-edad buckets as the legacy per-category CuentaPersonas().
#include "Problema.h"
#include <gtest/gtest.h>

class Contabilidad : public ::testing::Test {
protected:
    CProblema p;

    void SetUp() override
    {
        const unsigned int N = 800;
        p.m_numero_de_nodos = N;
        p.m_turnos_a_simular = 0;
        p.m_grafo.Inicia("test", N);

        // Deterministic, varied node states (including a few edad>65 to exercise the skip).
        for (unsigned int i = 0; i < N; i++)
        {
            CPersona &q = p.m_grafo.Nodo(i);
            q.m_edad             = 14 + (i % 55);                 // 14..68
            q.m_sexo             = (i % 2) ? HOMBRE : MUJER;
            q.m_homosexual       = (q.m_sexo == HOMBRE) && (i % 5 == 0);
            q.m_estado_salud_HR  = (i % 3 == 0) ? INFECTADO_HR : SUSCEPTIBLE_HR;
            q.m_estado_salud_LR  = (i % 4 == 0) ? INFECTADO_LR : SUSCEPTIBLE_LR;
            q.m_vacunado         = (i % 7 == 0);
            q.m_verrugable       = (i % 6 == 0);
            q.m_oncogenico       = (i % 8 == 0);
        }

        p.IniciaContabilidad();
        p.Contabiliza(0);
    }

    void expectEqual(const std::vector<unsigned int>& bucket, EVENTO_CONTABLE ev, const char* name)
    {
        for (unsigned int edad = 14; edad <= 65; edad++)
            EXPECT_EQ(bucket[edad - 14], p.CuentaPersonas(ev, edad))
                << name << " mismatch at edad " << edad;
    }
};

TEST_F(Contabilidad, SinglePassMatchesLegacyForEveryBucket)
{
    const REGISTRO_CONTABLE_TYPE &c = p.m_contabilidad[0];
    expectEqual(c.poblacion_por_edad_H,                       C_TOTALINDIVIDUOS_H,               "poblacion_H");
    expectEqual(c.poblacion_por_edad_M,                       C_TOTALINDIVIDUOS_M,               "poblacion_M");
    expectEqual(c.poblacion_por_edad_HOMO,                    C_TOTALINDIVIDUOS_HOMO,            "poblacion_HOMO");
    expectEqual(c.poblacion_por_edad_H_VERRUGABLE,            C_TOTALINDIVIDUOS_H_VERRUGABLE,    "H_VERRUGABLE");
    expectEqual(c.poblacion_por_edad_H_VERRUGABLE_HOMO,       C_TOTALINDIVIDUOS_H_VERRUGABLE_HOMO, "H_VERRUGABLE_HOMO");
    expectEqual(c.poblacion_por_edad_H_ONCOGENICO,            C_TOTALINDIVIDUOS_H_ONCOGENICO,    "H_ONCOGENICO");
    expectEqual(c.poblacion_por_edad_H_ONCOGENICO_HOMO,       C_TOTALINDIVIDUOS_H_ONCOGENICO_HOMO, "H_ONCOGENICO_HOMO");
    expectEqual(c.poblacion_por_edad_M_VERRUGABLE,            C_TOTALINDIVIDUOS_M_VERRUGABLE,    "M_VERRUGABLE");
    expectEqual(c.poblacion_por_edad_M_ONCOGENICO,            C_TOTALINDIVIDUOS_M_ONCOGENICO,    "M_ONCOGENICO");

    expectEqual(c.infectados_por_edad_HR_H,                   C_INFECTADO_HR_H,                  "HR_H");
    expectEqual(c.infectados_por_edad_HR_M,                   C_INFECTADO_HR_M,                  "HR_M");
    expectEqual(c.infectados_por_edad_HR_H_HOMO,              C_INFECTADO_HR_H_HOMO,             "HR_H_HOMO");
    expectEqual(c.infectados_por_edad_LR_H,                   C_INFECTADO_LR_H,                  "LR_H");
    expectEqual(c.infectados_por_edad_LR_M,                   C_INFECTADO_LR_M,                  "LR_M");
    expectEqual(c.infectados_por_edad_LR_H_HOMO,              C_INFECTADO_LR_H_HOMO,             "LR_H_HOMO");
    expectEqual(c.infectados_por_edad_HR_LR_H,                C_INFECTADO_HR_LR_H,               "HR_LR_H");
    expectEqual(c.infectados_por_edad_HR_LR_M,                C_INFECTADO_HR_LR_M,               "HR_LR_M");
    expectEqual(c.infectados_por_edad_HR_LR_H_HOMO,           C_INFECTADO_HR_LR_H_HOMO,          "HR_LR_H_HOMO");

    expectEqual(c.infectados_vacunados_por_edad_HR_H,         C_INFECTADO_VACUNADO_HR_H,         "V_HR_H");
    expectEqual(c.infectados_vacunados_por_edad_HR_M,         C_INFECTADO_VACUNADO_HR_M,         "V_HR_M");
    expectEqual(c.infectados_vacunados_por_edad_HR_H_HOMO,    C_INFECTADO_VACUNADO_HR_H_HOMO,    "V_HR_H_HOMO");
    expectEqual(c.infectados_vacunados_por_edad_LR_H,         C_INFECTADO_VACUNADO_LR_H,         "V_LR_H");
    expectEqual(c.infectados_vacunados_por_edad_LR_M,         C_INFECTADO_VACUNADO_LR_M,         "V_LR_M");
    expectEqual(c.infectados_vacunados_por_edad_LR_H_HOMO,    C_INFECTADO_VACUNADO_LR_H_HOMO,    "V_LR_H_HOMO");
    expectEqual(c.infectados_vacunados_por_edad_HR_LR_H,      C_INFECTADO_VACUNADO_HR_LR_H,      "V_HR_LR_H");
    expectEqual(c.infectados_vacunados_por_edad_HR_LR_M,      C_INFECTADO_VACUNADO_HR_LR_M,      "V_HR_LR_M");
    expectEqual(c.infectados_vacunados_por_edad_HR_LR_H_HOMO, C_INFECTADO_VACUNADO_HR_LR_H_HOMO, "V_HR_LR_H_HOMO");

    expectEqual(c.vacunados_hombres_por_edad,                 C_VACUNADOS_HOMBRES,               "vac_H");
    expectEqual(c.vacunados_mujeres_por_edad,                 C_VACUNADOS_MUJERES,               "vac_M");
    expectEqual(c.vacunados_homo_por_edad,                    C_VACUNADOS_HOMO,                  "vac_HOMO");
}
