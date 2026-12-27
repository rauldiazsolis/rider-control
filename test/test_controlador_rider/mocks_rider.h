#pragma once

#include <cstdint>

#include "control/led_hardware.h"
#include "entrada/entrada_hardware.h"
#include "hid/hid_hardware.h"

namespace rider_test {

class EntradaMock : public rider::IEntradaHardware {
  public:
    rider::EstadoBotones leerBotones() override {
        return botones;
    }

    int leerComandoSerial() override {
        const int cmd = comandoSerial;
        comandoSerial = -1;
        return cmd;
    }

    rider::EstadoBotones botones;
    int comandoSerial = -1;
};

class HidMock : public rider::IHidHardware {
  public:
    bool estaConectado() const override {
        return conectado;
    }

    void enviar(rider::AccionHid accion) override {
        ultimaAccion = accion;
        ++cantidadEnvios;
    }

    void liberar() override {
        ++cantidadLiberaciones;
    }

    bool conectado = false;
    rider::AccionHid ultimaAccion = rider::AccionHid::Ninguna;
    uint32_t cantidadEnvios = 0;
    uint32_t cantidadLiberaciones = 0;
};

class LedMock : public rider::ILedHardware {
  public:
    void escribir(bool encendido) override {
        ultimoEstado = encendido;
    }

    bool ultimoEstado = false;
};

}  // namespace rider_test

