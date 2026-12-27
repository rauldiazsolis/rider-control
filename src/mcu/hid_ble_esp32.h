#pragma once

#include <Arduino.h>
#include <HIDTypes.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>

#include "hid/hid_hardware.h"

namespace rider {

namespace ble_detalle {

constexpr uint8_t kReportIdKeyboard = 1;
constexpr uint8_t kReportIdConsumer = 2;

constexpr uint8_t kKeyEnter = 0x28;
constexpr uint8_t kKeyEscape = 0x29;
constexpr uint16_t kConsumerAcBack = 0x0224;

inline const uint8_t kHidReportDescriptor[] = {
    // --- Report ID 1: Keyboard ---
    0x05, 0x01,  // Usage Page (Generic Desktop)
    0x09, 0x06,  // Usage (Keyboard)
    0xA1, 0x01,  // Collection (Application)
    0x85, kReportIdKeyboard,
    0x05, 0x07,  //   Usage Page (Key Codes)
    0x19, 0xE0,  //   Usage Minimum (224)
    0x29, 0xE7,  //   Usage Maximum (231)
    0x15, 0x00,  //   Logical Minimum (0)
    0x25, 0x01,  //   Logical Maximum (1)
    0x75, 0x01,  //   Report Size (1)
    0x95, 0x08,  //   Report Count (8)
    0x81, 0x02,  //   Input (Data, Variable, Absolute) - Modifier byte
    0x95, 0x01,  //   Report Count (1)
    0x75, 0x08,  //   Report Size (8)
    0x81, 0x01,  //   Input (Constant) - Reserved byte
    0x95, 0x06,  //   Report Count (6)
    0x75, 0x08,  //   Report Size (8)
    0x15, 0x00,  //   Logical Minimum (0)
    0x25, 0x65,  //   Logical Maximum (101)
    0x05, 0x07,  //   Usage Page (Key Codes)
    0x19, 0x00,  //   Usage Minimum (0)
    0x29, 0x65,  //   Usage Maximum (101)
    0x81, 0x00,  //   Input (Data, Array) - Key arrays (6 bytes)
    0xC0,        // End Collection

    // --- Report ID 2: Consumer Control ---
    0x05, 0x0C,  // Usage Page (Consumer)
    0x09, 0x01,  // Usage (Consumer Control)
    0xA1, 0x01,  // Collection (Application)
    0x85, kReportIdConsumer,
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x03,  //   Logical Maximum (1023)
    0x19, 0x00,        //   Usage Minimum (0)
    0x2A, 0xFF, 0x03,  //   Usage Maximum (1023)
    0x75, 0x10,        //   Report Size (16)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x00,        //   Input (Data, Array)
    0xC0               // End Collection
};

}  // namespace ble_detalle

class HidBleEsp32 : public IHidHardware, private NimBLEServerCallbacks {
  public:
    void iniciar(const char* nombreDispositivo = "rider-control-poc") {
        NimBLEDevice::init(nombreDispositivo);
        NimBLEDevice::setSecurityAuth(true, false, true);

        NimBLEServer* server = NimBLEDevice::createServer();
        server->setCallbacks(this);

        hid_ = new NimBLEHIDDevice(server);
        inputKeyboard_ = hid_->getInputReport(ble_detalle::kReportIdKeyboard);
        inputConsumer_ = hid_->getInputReport(ble_detalle::kReportIdConsumer);

        hid_->setManufacturer("rider-control");
        hid_->setPnp(0x02, 0xe502, 0xa111, 0x0210);
        hid_->setHidInfo(0x00, 0x01);
        hid_->setReportMap(const_cast<uint8_t*>(ble_detalle::kHidReportDescriptor),
                           sizeof(ble_detalle::kHidReportDescriptor));
        server->start();

#if CONFIG_BT_NIMBLE_EXT_ADV
        NimBLEExtAdvertisement advData;
        advData.setLegacyAdvertising(true);
        advData.setScannable(true);
        advData.setConnectable(true);
        advData.setAppearance(HID_KEYBOARD);
        advData.setCompleteServices(hid_->getHidService()->getUUID());
        advData.setName(nombreDispositivo);

        NimBLEExtAdvertising* adv = server->getAdvertising();
        adv->setInstanceData(0, advData);
        const bool started = adv->start(0);
#else
        NimBLEAdvertising* adv = server->getAdvertising();
        adv->setAppearance(HID_KEYBOARD);
        adv->addServiceUUID(hid_->getHidService()->getUUID());
        adv->setName(nombreDispositivo);
        adv->enableScanResponse(true);
        const bool started = adv->start();
#endif

        hid_->setBatteryLevel(100);
        Serial.printf("[BLE] Advertising '%s' iniciado=%s\n",
                      nombreDispositivo, started ? "true" : "false");
    }

    bool estaConectado() const override {
        return conectado_;
    }

    void enviar(AccionHid accion) override {
        if (!conectado_ || inputKeyboard_ == nullptr || inputConsumer_ == nullptr) {
            return;
        }

        switch (accion) {
            case AccionHid::Accept: {
                uint8_t report[8] = {0, 0, ble_detalle::kKeyEnter, 0, 0, 0, 0, 0};
                inputKeyboard_->setValue(report, sizeof(report));
                inputKeyboard_->notify();
                Serial.println("[HID] -> Enter");
                return;
            }
            case AccionHid::Reject: {
                uint8_t report[8] = {0, 0, ble_detalle::kKeyEscape, 0, 0, 0, 0, 0};
                inputKeyboard_->setValue(report, sizeof(report));
                inputKeyboard_->notify();
                Serial.println("[HID] -> Escape");
                return;
            }
            case AccionHid::Back: {
                uint8_t report[2] = {
                    static_cast<uint8_t>(ble_detalle::kConsumerAcBack & 0xFF),
                    static_cast<uint8_t>((ble_detalle::kConsumerAcBack >> 8) & 0xFF),
                };
                inputConsumer_->setValue(report, sizeof(report));
                inputConsumer_->notify();
                Serial.println("[HID] -> AC Back");
                return;
            }
            case AccionHid::Ninguna:
                return;
        }
    }

    void liberar() override {
        if (!conectado_ || inputKeyboard_ == nullptr || inputConsumer_ == nullptr) {
            return;
        }

        uint8_t kbdReport[8] = {0};
        inputKeyboard_->setValue(kbdReport, sizeof(kbdReport));
        inputKeyboard_->notify();

        uint8_t consumerReport[2] = {0, 0};
        inputConsumer_->setValue(consumerReport, sizeof(consumerReport));
        inputConsumer_->notify();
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
    NimBLECharacteristic* inputKeyboard_ = nullptr;
    NimBLECharacteristic* inputConsumer_ = nullptr;
    bool conectado_ = false;
};

}  // namespace rider

