#include "control/controlador_rider.h"

namespace rider {

ControladorRider::ControladorRider(IEntradaHardware& entrada,
                                   IHidHardware& hid,
                                   ILedHardware& led,
                                   uint32_t debounceMs,
                                   uint32_t liberacionMs,
                                   uint32_t parpadeoAdvMs,
                                   uint32_t pulsoLedMs)
    : entrada_(entrada),
      hid_(hid),
      led_(led),
      lectorBotones_(debounceMs),
      liberacionMs_(liberacionMs),
      parpadeoAdvMs_(parpadeoAdvMs),
      pulsoLedMs_(pulsoLedMs) {}

void ControladorRider::tick(uint32_t ahoraMs) {
    const Lectura lectura = leer();
    const Salida salida = actualizar(lectura, ahoraMs);
    aplicar(salida, lectura.hidConectado, ahoraMs);
}

ControladorRider::Lectura ControladorRider::leer() {
    Lectura lectura;
    lectura.botones = entrada_.leerBotones();
    lectura.comandoSerial = entrada_.leerComandoSerial();
    lectura.hidConectado = hid_.estaConectado();
    return lectura;
}

ControladorRider::Salida ControladorRider::actualizar(const Lectura& lectura, uint32_t ahoraMs) {
    Salida salida;

    const EventosEntrada eventos = lectorBotones_.actualizar(lectura.botones, ahoraMs);
    for (uint8_t i = 0; i < kCantidadBotones; ++i) {
        if (eventos.flancoPresionado[i]) {
            salida.accionAEnviar = mapearBoton(i);
            break;
        }
    }

    if (salida.accionAEnviar == AccionHid::Ninguna) {
        salida.accionAEnviar = mapearComandoSerial(lectura.comandoSerial);
    }

    if (liberacionPendiente_ && static_cast<int32_t>(ahoraMs - liberarEnMs_) >= 0) {
        salida.liberar = true;
    }

    if (pulsoLedPendiente_ && static_cast<int32_t>(ahoraMs - finPulsoLedMs_) >= 0) {
        pulsoLedPendiente_ = false;
    }

    if (!lectura.hidConectado) {
        const uint32_t fase = ahoraMs / parpadeoAdvMs_;
        salida.ledEncendido = (fase % 2U) == 0U;
    } else if (salida.accionAEnviar != AccionHid::Ninguna || pulsoLedPendiente_) {
        salida.ledEncendido = false;
    } else {
        salida.ledEncendido = true;
    }

    return salida;
}

void ControladorRider::aplicar(const Salida& salida, bool hidConectado, uint32_t ahoraMs) {
    led_.escribir(salida.ledEncendido);

    if (!hidConectado) {
        liberacionPendiente_ = false;
        pulsoLedPendiente_ = false;
        return;
    }

    if (salida.accionAEnviar != AccionHid::Ninguna) {
        hid_.enviar(salida.accionAEnviar);
        liberacionPendiente_ = true;
        liberarEnMs_ = ahoraMs + liberacionMs_;
        pulsoLedPendiente_ = true;
        finPulsoLedMs_ = ahoraMs + pulsoLedMs_;
    }

    if (salida.liberar) {
        liberacionPendiente_ = false;
        hid_.liberar();
    }
}

AccionHid ControladorRider::mapearBoton(uint8_t indice) {
    switch (static_cast<BotonIndice>(indice)) {
        case BotonIndice::A:
            return AccionHid::Boton1;
        case BotonIndice::B:
            return AccionHid::Boton2;
        case BotonIndice::C:
            return AccionHid::Boton3;
    }
    return AccionHid::Ninguna;
}

AccionHid ControladorRider::mapearComandoSerial(int comando) {
    switch (comando) {
        case '1':
            return AccionHid::Boton1;
        case '2':
            return AccionHid::Boton2;
        case '3':
            return AccionHid::Boton3;
        default:
            return AccionHid::Ninguna;
    }
}

}  // namespace rider
