#pragma once

#include "entrada/entrada_tipos.h"

namespace rider {

class IEntradaHardware {
  public:
    virtual ~IEntradaHardware() = default;
    virtual EstadoBotones leerBotones() = 0;
    virtual int leerComandoSerial() = 0;
};

}  // namespace rider

