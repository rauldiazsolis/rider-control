#include <Arduino.h>

#include "control/controlador_rider.h"
#include "mcu/entrada_esp32.h"
#include "mcu/hid_ble_esp32.h"
#include "pines.h"

namespace {

rider::EntradaEsp32 gEntrada;
rider::HidBleEsp32 gHid;
rider::ControladorRider gControlador(gEntrada, gHid);

}  // namespace

void setup() {
    Serial.begin(115200);
    gEntrada.iniciar();

    Serial.println();
    Serial.println("=== rider-control — BLE HID (HAL) ===");
    Serial.printf("Pines (INPUT_PULLUP a GND): ACCEPT=%d, REJECT=%d, BACK=%d\n",
                  PIN_BTN_ACCEPT, PIN_BTN_REJECT, PIN_BTN_BACK);
    Serial.println("Comandos Serial de prueba: 1=Enter, 2=Escape, 3=AC Back");

    gHid.iniciar("rider-control-poc");
}

void loop() {
    gControlador.tick(millis());
}
