#pragma once

#include <cstdint>

#include "entrada/entrada_hardware.h"
#include "entrada/lector_botones.h"
#include "hid/hid_hardware.h"

namespace rider {

class ControladorRider {
  public:
    ControladorRider(IEntradaHardware& entrada,
                     IHidHardware& hid,
                     uint32_t debounceMs = 30,
                     uint32_t liberacionMs = 25);

    void tick(uint32_t ahoraMs);

  private:
    struct Lectura {
        EstadoBotones botones;
        int comandoSerial = -1;
    };

    struct Salida {
        AccionHid accionAEnviar = AccionHid::Ninguna;
        bool liberar = false;
    };

    Lectura leer();
    Salida actualizar(const Lectura& lectura, uint32_t ahoraMs);
    void aplicar(const Salida& salida, uint32_t ahoraMs);

    static AccionHid mapearBoton(uint8_t indice);
    static AccionHid mapearComandoSerial(int comando);

    IEntradaHardware& entrada_;
    IHidHardware& hid_;
    LectorBotones lectorBotones_;
    uint32_t liberacionMs_;
    bool liberacionPendiente_ = false;
    uint32_t liberarEnMs_ = 0;
};

}  // namespace rider

