#include <unity.h>

#include "entrada/lector_botones.h"

namespace {

rider::EstadoBotones soloBoton(uint8_t indice, bool presionado) {
    rider::EstadoBotones estado;
    estado.presionado[indice] = presionado;
    return estado;
}

}  // namespace

void setUp() {}
void tearDown() {}

void test_ignora_rebotes_menores_a_debounce() {
    rider::LectorBotones lector(30);

    auto ev1 = lector.actualizar(soloBoton(0, true), 0);
    auto ev2 = lector.actualizar(soloBoton(0, false), 15);
    auto ev3 = lector.actualizar(soloBoton(0, true), 25);
    auto ev4 = lector.actualizar(soloBoton(0, false), 40);

    TEST_ASSERT_FALSE(ev1.flancoPresionado[0]);
    TEST_ASSERT_FALSE(ev2.flancoPresionado[0]);
    TEST_ASSERT_FALSE(ev3.flancoPresionado[0]);
    TEST_ASSERT_FALSE(ev4.flancoPresionado[0]);
}

void test_emite_flanco_unico_al_estabilizar_pulsacion() {
    rider::LectorBotones lector(30);

    auto evInicio = lector.actualizar(soloBoton(0, true), 100);
    auto evAntes = lector.actualizar(soloBoton(0, true), 129);
    auto evExacto = lector.actualizar(soloBoton(0, true), 130);
    auto evMantenido = lector.actualizar(soloBoton(0, true), 200);

    TEST_ASSERT_FALSE(evInicio.flancoPresionado[0]);
    TEST_ASSERT_FALSE(evAntes.flancoPresionado[0]);
    TEST_ASSERT_TRUE(evExacto.flancoPresionado[0]);
    TEST_ASSERT_FALSE(evMantenido.flancoPresionado[0]);
}

void test_detecta_segunda_pulsacion_tras_soltar() {
    rider::LectorBotones lector(30);

    lector.actualizar(soloBoton(1, true), 0);
    auto ev1 = lector.actualizar(soloBoton(1, true), 30);
    TEST_ASSERT_TRUE(ev1.flancoPresionado[1]);

    lector.actualizar(soloBoton(1, false), 60);
    lector.actualizar(soloBoton(1, false), 90);

    lector.actualizar(soloBoton(1, true), 120);
    auto ev2 = lector.actualizar(soloBoton(1, true), 150);
    TEST_ASSERT_TRUE(ev2.flancoPresionado[1]);
}

void test_canales_abc_son_independientes() {
    rider::LectorBotones lector(30);

    rider::EstadoBotones crudo;
    crudo.presionado[0] = true;
    crudo.presionado[2] = true;

    lector.actualizar(crudo, 0);
    auto ev = lector.actualizar(crudo, 30);

    TEST_ASSERT_TRUE(ev.flancoPresionado[0]);
    TEST_ASSERT_FALSE(ev.flancoPresionado[1]);
    TEST_ASSERT_TRUE(ev.flancoPresionado[2]);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_ignora_rebotes_menores_a_debounce);
    RUN_TEST(test_emite_flanco_unico_al_estabilizar_pulsacion);
    RUN_TEST(test_detecta_segunda_pulsacion_tras_soltar);
    RUN_TEST(test_canales_abc_son_independientes);
    return UNITY_END();
}

