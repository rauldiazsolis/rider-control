#pragma once

#include <Arduino.h>
#include <HIDTypes.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

#include "hid/hid_hardware.h"

namespace rider {

namespace ble_detalle {

constexpr uint16_t kAppearanceGamepad = 0x03C4;
constexpr uint8_t kReportIdGamepad = 1;

// Descriptor HID Gamepad estándar para PC y Android Chrome:
// Byte 0: 3 botones (bits 0..2) + 5 bits de padding.
// Byte 1: Eje X (dummy en 0).
// Byte 2: Eje Y (dummy en 0).
inline const uint8_t kHidReportDescriptor[] = {
    0x05, 0x01,              // Usage Page (Generic Desktop)
    0x09, 0x05,              // Usage (Gamepad)
    0xA1, 0x01,              // Collection (Application)
    0x85, kReportIdGamepad,  //   Report ID (1)
    // Botones 1..4 (usamos 1, 2 y 4: A, B y X — evita el filtrado de Button 3 / BUTTON_C en Android)
    0x05, 0x09,              //   Usage Page (Button)
    0x19, 0x01,              //   Usage Minimum (Button 1)
    0x29, 0x04,              //   Usage Maximum (Button 4)
    0x15, 0x00,              //   Logical Minimum (0)
    0x25, 0x01,              //   Logical Maximum (1)
    0x75, 0x01,              //   Report Size (1)
    0x95, 0x04,              //   Report Count (4)
    0x81, 0x02,              //   Input (Data, Variable, Absolute)
    0x75, 0x04,              //   Report Size (4) - padding
    0x95, 0x01,              //   Report Count (1)
    0x81, 0x03,              //   Input (Constant, Variable, Absolute)
    // Ejes X, Y dummy (necesarios para que Android exponga Gamepad API)
    0x05, 0x01,              //   Usage Page (Generic Desktop)
    0x09, 0x01,              //   Usage (Pointer)
    0xA1, 0x00,              //   Collection (Physical)
    0x09, 0x30,              //     Usage (X)
    0x09, 0x31,              //     Usage (Y)
    0x15, 0x81,              //     Logical Minimum (-127)
    0x25, 0x7F,              //     Logical Maximum (127)
    0x75, 0x08,              //     Report Size (8)
    0x95, 0x02,              //     Report Count (2)
    0x81, 0x02,              //     Input (Data, Variable, Absolute)
    0xC0,                    //   End Collection
    0xC0                     // End Collection
};

}  // namespace ble_detalle

class HidBleEsp32 : public IHidHardware, private NimBLEServerCallbacks {
  public:
    void iniciar(const char* nombreDispositivo = "rider-control-gp") {
        NimBLEDevice::init(nombreDispositivo);
        NimBLEDevice::setSecurityAuth(true, false, true);

        NimBLEServer* server = NimBLEDevice::createServer();
        server->setCallbacks(this);

        hid_ = new NimBLEHIDDevice(server);
        inputGamepad_ = hid_->getInputReport(ble_detalle::kReportIdGamepad);

        hid_->setManufacturer("rider-control");
        hid_->setPnp(0x02, 0xe502, 0xa114, 0x0210);
        hid_->setHidInfo(0x00, 0x01);
        hid_->setReportMap(const_cast<uint8_t*>(ble_detalle::kHidReportDescriptor),
                           sizeof(ble_detalle::kHidReportDescriptor));
        server->start();

#if CONFIG_BT_NIMBLE_EXT_ADV
        NimBLEExtAdvertisement advData;
        advData.setLegacyAdvertising(true);
        advData.setScannable(true);
        advData.setConnectable(true);
        advData.setAppearance(ble_detalle::kAppearanceGamepad);
        advData.setCompleteServices(hid_->getHidService()->getUUID());
        advData.setName(nombreDispositivo);

        NimBLEExtAdvertising* adv = server->getAdvertising();
        adv->setInstanceData(0, advData);
        const bool started = adv->start(0);
#else
        NimBLEAdvertising* adv = server->getAdvertising();
        adv->setAppearance(ble_detalle::kAppearanceGamepad);
        adv->addServiceUUID(hid_->getHidService()->getUUID());
        adv->setName(nombreDispositivo);
        adv->enableScanResponse(true);
        const bool started = adv->start();
#endif

        hid_->setBatteryLevel(100);
        Serial.printf("[BLE] Advertising Gamepad '%s' iniciado=%s\n",
                      nombreDispositivo, started ? "true" : "false");
    }

    bool estaConectado() const override {
        return conectado_;
    }

    void enviar(AccionHid accion) override {
        if (!conectado_ || inputGamepad_ == nullptr) {
            return;
        }

        uint8_t mask = 0;
        switch (accion) {
            case AccionHid::Boton1:
                mask = 0x01;
                break;
            case AccionHid::Boton2:
                mask = 0x02;
                break;
            case AccionHid::Boton3:
                mask = 0x08;  // Button 4 (X)
                break;
            case AccionHid::Ninguna:
                return;
        }

        uint8_t report[3] = {mask, 0x00, 0x00};
        inputGamepad_->setValue(report, sizeof(report));
        inputGamepad_->notify();
        Serial.printf("[HID] -> %s (0x%02X)\n", nombreAccionHid(accion), mask);
    }

    void liberar() override {
        if (!conectado_ || inputGamepad_ == nullptr) {
            return;
        }

        uint8_t report[3] = {0x00, 0x00, 0x00};
        inputGamepad_->setValue(report, sizeof(report));
        inputGamepad_->notify();
    }

  private:
    void onConnect(NimBLEServer* /*server*/, NimBLEConnInfo& connInfo) override {
        conectado_ = true;
        Serial.printf("[BLE] Conectado: %s\n", connInfo.getAddress().toString().c_str());
    }

    void onDisconnect(NimBLEServer* server, NimBLEConnInfo& /*connInfo*/, int reason) override {
        conectado_ = false;
        Serial.printf("[BLE] Desconectado (reason=%d) — reiniciando advertising\n", reason);
#if CONFIG_BT_NIMBLE_EXT_ADV
        server->startAdvertising(0);
#else
        server->startAdvertising();
#endif
    }

    NimBLEHIDDevice* hid_ = nullptr;
    NimBLECharacteristic* inputGamepad_ = nullptr;
    bool conectado_ = false;
};

}  // namespace rider
