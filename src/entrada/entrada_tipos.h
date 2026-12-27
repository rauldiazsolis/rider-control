#pragma once

#include <cstdint>

namespace rider {

constexpr uint8_t kCantidadBotones = 3;

enum class BotonIndice : uint8_t {
    Primero = 0,
    Segundo = 1,
    Tercero = 2,
};

struct EstadoBotones {
    bool presionado[kCantidadBotones] = {false, false, false};
};

struct EventosEntrada {
    bool flancoPresionado[kCantidadBotones] = {false, false, false};
};

}  // namespace rider

