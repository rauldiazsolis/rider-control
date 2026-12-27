#pragma once

#include <cstdint>

namespace rider {

enum class AccionHid : uint8_t {
    Ninguna,
    Boton1,
    Boton2,
    Boton3,
};

inline const char* nombreAccionHid(AccionHid accion) {
    switch (accion) {
        case AccionHid::Boton1:
            return "BTN1";
        case AccionHid::Boton2:
            return "BTN2";
        case AccionHid::Boton3:
            return "BTN3";
        case AccionHid::Ninguna:
            return "NONE";
    }
    return "NONE";
}

}  // namespace rider
