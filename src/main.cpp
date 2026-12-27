#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEHIDDevice.h>
#include <HIDTypes.h>

#include "pines.h"

namespace {

// Report ID 1: Keyboard (modifier + reserved + 6 keys)
// Report ID 2: Consumer Control (16-bit usage, e.g. AC Back 0x0224)
constexpr uint8_t kReportIdKeyboard = 1;
constexpr uint8_t kReportIdConsumer = 2;

constexpr uint8_t kKeyEnter = 0x28;
constexpr uint8_t kKeyEscape = 0x29;
constexpr uint16_t kConsumerAcBack = 0x0224;

constexpr uint32_t kDebounceMs = 30;
constexpr uint32_t kKeyReleaseDelayMs = 25;

// Descriptor HID mínimo: teclado estándar + consumer control (AC Back).
const uint8_t kHidReportDescriptor[] = {
    // --- Report ID 1: Keyboard ---
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x06,        // Usage (Keyboard)
    0xA1, 0x01,        // Collection (Application)
    0x85, kReportIdKeyboard,
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0xE0,        //   Usage Minimum (224)
    0x29, 0xE7,        //   Usage Maximum (231)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data, Variable, Absolute) - Modifier byte
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x01,        //   Input (Constant) - Reserved byte
    0x95, 0x06,        //   Report Count (6)
    0x75, 0x08,        //   Report Size (8)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x65,        //   Logical Maximum (101)
    0x05, 0x07,        //   Usage Page (Key Codes)
    0x19, 0x00,        //   Usage Minimum (0)
    0x29, 0x65,        //   Usage Maximum (101)
    0x81, 0x00,        //   Input (Data, Array) - Key arrays (6 bytes)
    0xC0,              // End Collection

    // --- Report ID 2: Consumer Control ---
    0x05, 0x0C,        // Usage Page (Consumer)
    0x09, 0x01,        // Usage (Consumer Control)
    0xA1, 0x01,        // Collection (Application)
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

enum class Action : uint8_t {
    None,
    Accept,
    Reject,
    Back,
};

struct ButtonState {
    uint8_t pin;
    const char* name;
    Action action;
    bool stablePressed = false;
    bool lastRawPressed = false;
    uint32_t lastChangeMs = 0;
};

NimBLEHIDDevice* gHid = nullptr;
NimBLECharacteristic* gInputKeyboard = nullptr;
NimBLECharacteristic* gInputConsumer = nullptr;

bool gConnected = false;
bool gReleasePending = false;
uint32_t gReleaseAtMs = 0;

ButtonState gButtons[] = {
    {static_cast<uint8_t>(PIN_BTN_ACCEPT), "ACCEPT (Enter)", Action::Accept},
    {static_cast<uint8_t>(PIN_BTN_REJECT), "REJECT (Esc)", Action::Reject},
    {static_cast<uint8_t>(PIN_BTN_BACK), "BACK (AC Back)", Action::Back},
};

class BleServerCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* server, NimBLEConnInfo& connInfo) override {
        gConnected = true;
        Serial.printf("[BLE] Conectado: %s\n", connInfo.getAddress().toString().c_str());
    }

    void onDisconnect(NimBLEServer* server, NimBLEConnInfo& connInfo, int reason) override {
        gConnected = false;
        gReleasePending = false;
        Serial.printf("[BLE] Desconectado (reason=%d) — reiniciando advertising\n", reason);
#if CONFIG_BT_NIMBLE_EXT_ADV
        server->startAdvertising(0);
#else
        server->startAdvertising();
#endif
    }
};

BleServerCallbacks gServerCallbacks;

void initBleHid() {
    NimBLEDevice::init("rider-control-poc");
    NimBLEDevice::setSecurityAuth(true, false, true);

    NimBLEServer* server = NimBLEDevice::createServer();
    server->setCallbacks(&gServerCallbacks);

    gHid = new NimBLEHIDDevice(server);
    gInputKeyboard = gHid->getInputReport(kReportIdKeyboard);
    gInputConsumer = gHid->getInputReport(kReportIdConsumer);

    gHid->setManufacturer("rider-control");
    gHid->setPnp(0x02, 0xe502, 0xa111, 0x0210);
    gHid->setHidInfo(0x00, 0x01);
    gHid->setReportMap(const_cast<uint8_t*>(kHidReportDescriptor), sizeof(kHidReportDescriptor));
    server->start();

#if CONFIG_BT_NIMBLE_EXT_ADV
    NimBLEExtAdvertisement advData;
    advData.setLegacyAdvertising(true);
    advData.setScannable(true);
    advData.setConnectable(true);
    advData.setAppearance(HID_KEYBOARD);
    advData.setCompleteServices(gHid->getHidService()->getUUID());
    advData.setName("rider-control-poc");

    NimBLEExtAdvertising* adv = server->getAdvertising();
    adv->setInstanceData(0, advData);
    const bool started = adv->start(0);
#else
    NimBLEAdvertising* adv = server->getAdvertising();
    adv->setAppearance(HID_KEYBOARD);
    adv->addServiceUUID(gHid->getHidService()->getUUID());
    adv->setName("rider-control-poc");
    adv->enableScanResponse(true);
    const bool started = adv->start();
#endif

    gHid->setBatteryLevel(100);
    Serial.printf("[BLE] Advertising 'rider-control-poc' iniciado=%s\n",
                  started ? "true" : "false");
}

void releaseAllReports() {
    if (!gConnected || gInputKeyboard == nullptr || gInputConsumer == nullptr) {
        return;
    }
    uint8_t kbdReport[8] = {0};
    gInputKeyboard->setValue(kbdReport, sizeof(kbdReport));
    gInputKeyboard->notify();

    uint8_t consumerReport[2] = {0, 0};
    gInputConsumer->setValue(consumerReport, sizeof(consumerReport));
    gInputConsumer->notify();
}

void triggerAction(Action action, const char* source) {
    if (!gConnected) {
        Serial.printf("[BTN] (%s) Ignorado: BLE no conectado\n", source);
        return;
    }

    switch (action) {
        case Action::Accept: {
            uint8_t report[8] = {0, 0, kKeyEnter, 0, 0, 0, 0, 0};
            gInputKeyboard->setValue(report, sizeof(report));
            gInputKeyboard->notify();
            Serial.printf("[HID] (%s) -> Enter\n", source);
            break;
        }
        case Action::Reject: {
            uint8_t report[8] = {0, 0, kKeyEscape, 0, 0, 0, 0, 0};
            gInputKeyboard->setValue(report, sizeof(report));
            gInputKeyboard->notify();
            Serial.printf("[HID] (%s) -> Escape\n", source);
            break;
        }
        case Action::Back: {
            uint8_t report[2] = {
                static_cast<uint8_t>(kConsumerAcBack & 0xFF),
                static_cast<uint8_t>((kConsumerAcBack >> 8) & 0xFF),
            };
            gInputConsumer->setValue(report, sizeof(report));
            gInputConsumer->notify();
            Serial.printf("[HID] (%s) -> AC Back\n", source);
            break;
        }
        case Action::None:
            return;
    }

    gReleasePending = true;
    gReleaseAtMs = millis() + kKeyReleaseDelayMs;
}

void pollButtons(uint32_t nowMs) {
    for (auto& btn : gButtons) {
        const bool rawPressed = (digitalRead(btn.pin) == LOW);
        if (rawPressed != btn.lastRawPressed) {
            btn.lastRawPressed = rawPressed;
            btn.lastChangeMs = nowMs;
        }
        if ((nowMs - btn.lastChangeMs) < kDebounceMs) {
            continue;
        }
        if (rawPressed != btn.stablePressed) {
            btn.stablePressed = rawPressed;
            if (btn.stablePressed) {
                triggerAction(btn.action, btn.name);
            }
        }
    }
}

void pollSerialCommands() {
    while (Serial.available() > 0) {
        const int ch = Serial.read();
        switch (ch) {
            case '1':
                triggerAction(Action::Accept, "Serial 1");
                break;
            case '2':
                triggerAction(Action::Reject, "Serial 2");
                break;
            case '3':
                triggerAction(Action::Back, "Serial 3");
                break;
            default:
                break;
        }
    }
}

}  // namespace

void setup() {
    Serial.begin(115200);
    for (const auto& btn : gButtons) {
        pinMode(btn.pin, INPUT_PULLUP);
    }

    Serial.println();
    Serial.println("=== rider-control — Spike BLE HID (Sesion 1 POC) ===");
    Serial.printf("Pines (INPUT_PULLUP a GND): ACCEPT=%d, REJECT=%d, BACK=%d\n",
                  PIN_BTN_ACCEPT, PIN_BTN_REJECT, PIN_BTN_BACK);
    Serial.println("Comandos Serial de prueba: 1=Enter, 2=Escape, 3=AC Back");

    initBleHid();
}

void loop() {
    const uint32_t nowMs = millis();

    pollButtons(nowMs);
    pollSerialCommands();

    if (gReleasePending && static_cast<int32_t>(nowMs - gReleaseAtMs) >= 0) {
        gReleasePending = false;
        releaseAllReports();
    }
}

