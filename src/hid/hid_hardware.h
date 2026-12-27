#pragma once

#include "hid/hid_tipos.h"

namespace rider {

class IHidHardware {
  public:
    virtual ~IHidHardware() = default;
    virtual bool estaConectado() const = 0;
    virtual void enviar(AccionHid accion) = 0;
    virtual void liberar() = 0;
};

}  // namespace rider

