#pragma once

#include <cstdint>

#include "control/led_hardware.h"
#include "entrada/entrada_hardware.h"
#include "entrada/lector_botones.h"
#include "hid/hid_hardware.h"

namespace rider {

class ControladorRider {
  public:
    ControladorRider(IEntradaHardware& entrada,
                     IHidHardware& hid,
                     ILedHardware& led,
                     uint32_t debounceMs = 30,
                     uint32_t liberacionMs = 100,
                     uint32_t parpadeoAdvMs = 500,
                     uint32_t pulsoLedMs = 100);

    void tick(uint32_t ahoraMs);

  private:
    struct Lectura {
        EstadoBotones botones;
        int comandoSerial = -1;
        bool hidConectado = false;
    };

    struct Salida {
        AccionHid accionAEnviar = AccionHid::Ninguna;
        bool liberar = false;
        bool ledEncendido = false;
    };

    Lectura leer();
    Salida actualizar(const Lectura& lectura, uint32_t ahoraMs);
    void aplicar(const Salida& salida, bool hidConectado, uint32_t ahoraMs);

    static AccionHid mapearBoton(uint8_t indice);
    static AccionHid mapearComandoSerial(int comando);

    IEntradaHardware& entrada_;
    IHidHardware& hid_;
    ILedHardware& led_;
    LectorBotones lectorBotones_;
    uint32_t liberacionMs_;
    uint32_t parpadeoAdvMs_;
    uint32_t pulsoLedMs_;
    bool liberacionPendiente_ = false;
    uint32_t liberarEnMs_ = 0;
    bool pulsoLedPendiente_ = false;
    uint32_t finPulsoLedMs_ = 0;
};

}  // namespace rider
