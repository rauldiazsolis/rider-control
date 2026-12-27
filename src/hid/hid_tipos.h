#pragma once

#include <cstdint>

namespace rider {

enum class AccionHid : uint8_t {
    Ninguna,
    Accept,
    Reject,
    Back,
};

inline const char* nombreAccionHid(AccionHid accion) {
    switch (accion) {
        case AccionHid::Accept:
            return "ACCEPT (Enter)";
        case AccionHid::Reject:
            return "REJECT (Esc)";
        case AccionHid::Back:
            return "BACK (AC Back)";
        case AccionHid::Ninguna:
            return "NONE";
    }
    return "NONE";
}

}  // namespace rider

