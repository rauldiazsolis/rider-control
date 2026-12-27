#pragma once

namespace rider {

class ILedHardware {
  public:
    virtual ~ILedHardware() = default;
    virtual void escribir(bool encendido) = 0;
};

}  // namespace rider

