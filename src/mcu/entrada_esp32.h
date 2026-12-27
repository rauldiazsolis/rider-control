#pragma once

#include <Arduino.h>

#include "entrada/entrada_hardware.h"
#include "pines.h"

namespace rider {

class EntradaEsp32 : public IEntradaHardware {
  public:
    void iniciar() {
        pinMode(PIN_BTN_A, INPUT_PULLUP);
        pinMode(PIN_BTN_B, INPUT_PULLUP);
        pinMode(PIN_BTN_C, INPUT_PULLUP);
    }

    EstadoBotones leerBotones() override {
        EstadoBotones estado;
        estado.presionado[0] = (digitalRead(PIN_BTN_A) == LOW);
        estado.presionado[1] = (digitalRead(PIN_BTN_B) == LOW);
        estado.presionado[2] = (digitalRead(PIN_BTN_C) == LOW);
        return estado;
    }

    int leerComandoSerial() override {
        if (Serial.available() <= 0) {
            return -1;
        }
        return Serial.read();
    }
};

}  // namespace rider
