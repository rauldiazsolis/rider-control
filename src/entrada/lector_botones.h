#pragma once

#include <cstdint>

#include "entrada/entrada_tipos.h"

namespace rider {

class LectorBotones {
  public:
    explicit LectorBotones(uint32_t debounceMs = 30);

    EventosEntrada actualizar(const EstadoBotones& crudo, uint32_t ahoraMs);

  private:
    struct EstadoCanal {
        bool establePresionado = false;
        bool ultimoCrudoPresionado = false;
        uint32_t ultimoCambioMs = 0;
    };

    uint32_t debounceMs_;
    EstadoCanal canales_[kCantidadBotones];
};

}  // namespace rider

