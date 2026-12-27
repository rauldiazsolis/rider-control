#include "entrada/lector_botones.h"

namespace rider {

LectorBotones::LectorBotones(uint32_t debounceMs) : debounceMs_(debounceMs) {}

EventosEntrada LectorBotones::actualizar(const EstadoBotones& crudo, uint32_t ahoraMs) {
    EventosEntrada eventos;

    for (uint8_t i = 0; i < kCantidadBotones; ++i) {
        auto& canal = canales_[i];
        const bool raw = crudo.presionado[i];

        if (raw != canal.ultimoCrudoPresionado) {
            canal.ultimoCrudoPresionado = raw;
            canal.ultimoCambioMs = ahoraMs;
        }

        if ((ahoraMs - canal.ultimoCambioMs) < debounceMs_) {
            continue;
        }

        if (raw == canal.establePresionado) {
            continue;
        }

        canal.establePresionado = raw;
        if (canal.establePresionado) {
            eventos.flancoPresionado[i] = true;
        }
    }

    return eventos;
}

}  // namespace rider

