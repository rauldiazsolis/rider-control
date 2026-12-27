#pragma once

#include <Arduino.h>

#include "control/led_hardware.h"
#include "pines.h"

namespace rider {

class LedEsp32 : public ILedHardware {
  public:
    void iniciar() {
        pinMode(PIN_LED_ESTADO, OUTPUT);
        escribir(false);
    }

    void escribir(bool encendido) override {
        const bool nivelAlto = LED_ESTADO_ACTIVO_LOW ? !encendido : encendido;
        digitalWrite(PIN_LED_ESTADO, nivelAlto ? HIGH : LOW);
    }
};

}  // namespace rider

