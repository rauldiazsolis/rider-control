#include <Arduino.h>

#include "control/controlador_rider.h"
#include "mcu/entrada_esp32.h"
#include "mcu/hid_ble_esp32.h"
#include "mcu/led_esp32.h"
#include "pines.h"

namespace {

rider::EntradaEsp32 gEntrada;
rider::HidBleEsp32 gHid;
rider::LedEsp32 gLed;
rider::ControladorRider gControlador(gEntrada, gHid, gLed);

}  // namespace

void setup() {
    Serial.begin(115200);
    gEntrada.iniciar();
    gLed.iniciar();

    Serial.println();
    Serial.println("=== rider-control — BLE HID (HAL) ===");
    Serial.printf("Pines (INPUT_PULLUP a GND): A=%d, B=%d, C=%d | LED=%d\n",
                  PIN_BTN_A, PIN_BTN_B, PIN_BTN_C, PIN_LED_ESTADO);
    Serial.println("Mapeo inicial: A=Accept(Enter), B=Reject(Esc), C=Back(AC Back)");
    Serial.println("Comandos Serial de prueba: 1=A, 2=B, 3=C");

    gHid.iniciar("rider-control-poc");
}

void loop() {
    gControlador.tick(millis());
}
