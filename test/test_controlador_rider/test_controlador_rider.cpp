#include <unity.h>

#include "control/controlador_rider.h"
#include "mocks_rider.h"

namespace {

void pulsarBoton(rider_test::EntradaMock& entrada,
                 rider::ControladorRider& ctrl,
                 uint8_t indice,
                 uint32_t tInicioMs) {
    entrada.botones.presionado[indice] = true;
    ctrl.tick(tInicioMs);
    ctrl.tick(tInicioMs + 30);
}

void soltarBotones(rider_test::EntradaMock& entrada,
                   rider::ControladorRider& ctrl,
                   uint32_t tInicioMs) {
    entrada.botones = rider::EstadoBotones{};
    ctrl.tick(tInicioMs);
    ctrl.tick(tInicioMs + 30);
}

}  // namespace

void setUp() {}
void tearDown() {}

void test_desconectado_parpadea_led_e_ignora_botones() {
    rider_test::EntradaMock entrada;
    rider_test::HidMock hid;
    rider_test::LedMock led;
    rider::ControladorRider ctrl(entrada, hid, led, 30, 25, 500, 100);

    ctrl.tick(0);
    TEST_ASSERT_TRUE(led.ultimoEstado);

    ctrl.tick(500);
    TEST_ASSERT_FALSE(led.ultimoEstado);

    pulsarBoton(entrada, ctrl, 0, 600);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);

    // Al reconectar no debe quedar ninguna liberación pendiente.
    hid.conectado = true;
    ctrl.tick(700);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);
    TEST_ASSERT_TRUE(led.ultimoEstado);
}

void test_conectado_mapea_abc_a_accept_reject_back() {
    rider_test::EntradaMock entrada;
    rider_test::HidMock hid;
    rider_test::LedMock led;
    hid.conectado = true;
    rider::ControladorRider ctrl(entrada, hid, led, 30, 25, 500, 100);

    pulsarBoton(entrada, ctrl, 0, 0);
    TEST_ASSERT_EQUAL_UINT32(1, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Accept),
                          static_cast<int>(hid.ultimaAccion));
    soltarBotones(entrada, ctrl, 100);

    pulsarBoton(entrada, ctrl, 1, 200);
    TEST_ASSERT_EQUAL_UINT32(2, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Reject),
                          static_cast<int>(hid.ultimaAccion));
    soltarBotones(entrada, ctrl, 300);

    pulsarBoton(entrada, ctrl, 2, 400);
    TEST_ASSERT_EQUAL_UINT32(3, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Back),
                          static_cast<int>(hid.ultimaAccion));
}

void test_liberacion_hid_y_pulso_led_no_bloqueantes() {
    rider_test::EntradaMock entrada;
    rider_test::HidMock hid;
    rider_test::LedMock led;
    hid.conectado = true;
    rider::ControladorRider ctrl(entrada, hid, led, 30, 25, 500, 100);

    // En reposo conectado: LED fijo encendido.
    ctrl.tick(0);
    TEST_ASSERT_TRUE(led.ultimoEstado);

    // Pulsación en t=30: envía HID y apaga LED para confirmar.
    pulsarBoton(entrada, ctrl, 0, 0);
    TEST_ASSERT_EQUAL_UINT32(1, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);
    TEST_ASSERT_FALSE(led.ultimoEstado);

    // Antes de 25 ms no libera; LED sigue apagado.
    ctrl.tick(54);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);
    TEST_ASSERT_FALSE(led.ultimoEstado);

    // A los 25 ms libera HID; LED sigue en pulso hasta t=130.
    ctrl.tick(55);
    TEST_ASSERT_EQUAL_UINT32(1, hid.cantidadLiberaciones);
    TEST_ASSERT_FALSE(led.ultimoEstado);

    // Al vencer los 100 ms el LED vuelve a encendido fijo.
    ctrl.tick(130);
    TEST_ASSERT_TRUE(led.ultimoEstado);
}

void test_comandos_serial_mapean_y_descartan_invalidos() {
    rider_test::EntradaMock entrada;
    rider_test::HidMock hid;
    rider_test::LedMock led;
    hid.conectado = true;
    rider::ControladorRider ctrl(entrada, hid, led, 30, 25, 500, 100);

    entrada.comandoSerial = 'x';
    ctrl.tick(0);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadEnvios);

    entrada.comandoSerial = '1';
    ctrl.tick(10);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Accept),
                          static_cast<int>(hid.ultimaAccion));

    entrada.comandoSerial = '2';
    ctrl.tick(20);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Reject),
                          static_cast<int>(hid.ultimaAccion));

    entrada.comandoSerial = '3';
    ctrl.tick(30);
    TEST_ASSERT_EQUAL_INT(static_cast<int>(rider::AccionHid::Back),
                          static_cast<int>(hid.ultimaAccion));
    TEST_ASSERT_EQUAL_UINT32(3, hid.cantidadEnvios);
}

void test_desconexion_abrupta_limpia_liberacion_pendiente() {
    rider_test::EntradaMock entrada;
    rider_test::HidMock hid;
    rider_test::LedMock led;
    hid.conectado = true;
    rider::ControladorRider ctrl(entrada, hid, led, 30, 25, 500, 100);

    pulsarBoton(entrada, ctrl, 0, 0);
    TEST_ASSERT_EQUAL_UINT32(1, hid.cantidadEnvios);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);

    // Se desconecta antes de liberar.
    hid.conectado = false;
    ctrl.tick(40);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);

    // Reconecta más tarde: no debe disparar liberación espuria.
    hid.conectado = true;
    ctrl.tick(1000);
    TEST_ASSERT_EQUAL_UINT32(0, hid.cantidadLiberaciones);
    TEST_ASSERT_TRUE(led.ultimoEstado);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_desconectado_parpadea_led_e_ignora_botones);
    RUN_TEST(test_conectado_mapea_abc_a_accept_reject_back);
    RUN_TEST(test_liberacion_hid_y_pulso_led_no_bloqueantes);
    RUN_TEST(test_comandos_serial_mapean_y_descartan_invalidos);
    RUN_TEST(test_desconexion_abrupta_limpia_liberacion_pendiente);
    return UNITY_END();
}

