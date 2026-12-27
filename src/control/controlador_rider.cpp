#include "control/controlador_rider.h"

namespace rider {

ControladorRider::ControladorRider(IEntradaHardware& entrada,
                                   IHidHardware& hid,
                                   uint32_t debounceMs,
                                   uint32_t liberacionMs)
    : entrada_(entrada),
      hid_(hid),
      lectorBotones_(debounceMs),
      liberacionMs_(liberacionMs) {}

void ControladorRider::tick(uint32_t ahoraMs) {
    const Lectura lectura = leer();
    const Salida salida = actualizar(lectura, ahoraMs);
    aplicar(salida, ahoraMs);
}

ControladorRider::Lectura ControladorRider::leer() {
    Lectura lectura;
    lectura.botones = entrada_.leerBotones();
    lectura.comandoSerial = entrada_.leerComandoSerial();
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

    return salida;
}

void ControladorRider::aplicar(const Salida& salida, uint32_t ahoraMs) {
    if (!hid_.estaConectado()) {
        liberacionPendiente_ = false;
        return;
    }

    if (salida.accionAEnviar != AccionHid::Ninguna) {
        hid_.enviar(salida.accionAEnviar);
        liberacionPendiente_ = true;
        liberarEnMs_ = ahoraMs + liberacionMs_;
    }

    if (salida.liberar) {
        liberacionPendiente_ = false;
        hid_.liberar();
    }
}

AccionHid ControladorRider::mapearBoton(uint8_t indice) {
    switch (static_cast<BotonIndice>(indice)) {
        case BotonIndice::Primero:
            return AccionHid::Accept;
        case BotonIndice::Segundo:
            return AccionHid::Reject;
        case BotonIndice::Tercero:
            return AccionHid::Back;
    }
    return AccionHid::Ninguna;
}

AccionHid ControladorRider::mapearComandoSerial(int comando) {
    switch (comando) {
        case '1':
            return AccionHid::Accept;
        case '2':
            return AccionHid::Reject;
        case '3':
            return AccionHid::Back;
        default:
            return AccionHid::Ninguna;
    }
}

}  // namespace rider

