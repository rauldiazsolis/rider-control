# Plan del Proyecto — `rider-control`

Hoja de ruta unificada (Firmware + Mecánica 3D) organizada por fases: **POC → EVT → DVT → PVT → MP**.
*(Todo el software, configuración, versionado y OTA se completan antes de encarar el diseño de la carcasa.)*

> **Pendiente en rama aparte:** `feat/hid-dual-mode` (commit `a3d268d`, **sin cerrar ni mergear**) — **Dual-Mode HID (`Gamepad` ↔ `Keyboard + Consumer`)** compilado y `9/9 PASSED` en `native`, pendiente de prueba física en `esp32-c3-supermini` (`COM6`).

---

## Progreso General

- [x] **Sesión 1 (POC):** Evaluación de hardware y transporte Android (`esp32-c3-supermini` vs `nodemcu-32s` vs `esp32-s3`)
- [x] **Sesión 2 (POC):** Esqueleto PlatformIO (`native` + placas), refactor HAL, `A/B/C`, LED azul y tests
- [x] **Sesión 3 (POC):** BLE Gamepad, web simulador de delivery y validación real en Android (HyperOS)
- [ ] **Sesión 4 (DVT):** Configuración de botones, perfiles, NVS y servicio de comandos (sin WiFi permanente)
- [ ] **Sesión 5 (DVT):** Versionado de firmware y OTA (previo a cerrar la carcasa)
- [x] **Sesión 6 (EVT):** Diseño mecánico paramétrico `cad/carcasas/manillar/` (OpenSCAD + BOSL2) e interferencias
- [ ] **Sesión 7 (EVT):** Primera impresión 3D, montaje y prueba real en manillar (moto/bicicleta)
- [ ] **Sesión 8 (DVT):** Robustez física (estanqueidad/lluvia, cableado/tensión USB, vibración, ergonomía con guantes)

---

## Sesión 1 (POC): Evaluación de hardware y transporte Android
**Objetivo:** Determinar hasta dónde se puede llegar con el hardware disponible (`esp32-c3-supermini` y `nodemcu-32s`) considerando que la `esp32-c3` cuesta 3–5× menos que la `esp32-s3`.

- [x] Definir los **3 botones** y las acciones mínimas necesarias en Android (inicial: `Enter` / `Escape` / `AC Back`; en Sesión 2 se renombran a `A`, `B`, `C` con significado configurable)
- [x] Probar en Android real hasta dónde llega **`esp32-c3-supermini`** — **Validado:** `NimBLE-Arduino@2.6.1` en modo *legacy connectable* conectó y envió `AC Back`, `Escape` y `Enter` en teléfono real (`COM6`). Estructura `boards/{nodemcu-32s, esp32-c3-supermini}/` replicada de `semaforo_tek002`.
- [x] Actualizar `platformio.ini` base (`nodemcu-32s`, `esp32-c3-supermini`, `esp32-c3-supermini-wokwi`)

---

## Sesión 2 (POC): Esqueleto Firmware, Refactor y Dominio de 3 Botones (`A`, `B`, `C`)
- [x] Agregar `[env:native]` en `platformio.ini` manteniendo `nodemcu-32s`, `esp32-c3-supermini` y `esp32-c3-supermini-wokwi` (con test humo Unity pasando en PC)
- [x] Refactorizar el spike monolítico `src/main.cpp` de Sesión 1 a arquitectura en capas HAL (`src/entrada/`, `src/control/`, `src/hid/`, `src/mcu/`), interfaces `*_hardware.h` y ciclo explícito **Leer → Actualizar → Aplicar** — validado en `esp32-c3-supermini` (`COM6`), `nodemcu-32s` y `pio test -e native`
- [x] Renombrar botones físicos a **`A`, `B`, `C`** (mapeo por defecto: `A = Accept`, `B = Reject`, `C = Back`) y agregar realimentación visual con el **LED azul** de la placa (`GPIO 2` en `nodemcu-32s`, `GPIO 8` activo en `LOW` en `esp32-c3-supermini`) — validado en `esp32-c3-supermini` (`COM6`)
- [x] Implementar tests unitarios y de integración con mocks bajo `test/` y verificar `pio test -e native` + `pio run` en los entornos de placa — `9/9 PASSED` en `3.18 s`, `esp32-c3-supermini` y `nodemcu-32s` en `SUCCESS`

---

## Sesión 3 (POC): BLE Gamepad y Web Simulador de Delivery
- [x] Migrar perfil BLE HID a **Gamepad** (3 botones genéricos sin significado fijo: `A = Btn1`, `B = Btn2`, `C = Btn3`) actualizando `src/hid/`, `src/mcu/hid_ble_esp32.h` y tests `native` — validado como `rider-control-gp` (`e502:a114`, **ejes X/Y dummy + botones 1/2/4**, pulso **`100 ms`**) en PC, Xiaomi Redmi Note 12 Pro (HyperOS 1.0.34.0) y Moto Edge 40 Pro
- [x] Crear web simulador de delivery estática (fuera del firmware, `web/simulador_delivery.html`) usando **Gamepad API** (`standby` → `pedido entrante` → `en tránsito` → `cierre`) — publicada en GitHub Pages (`https://rauldiazsolis.github.io/rider-control/`)
- [x] Validar en Android real (**Redmi Note 12 Pro, HyperOS 1.0.34.0** y **Moto Edge 40 Pro**): los 3 botones (`A`, `B`, `C`) funcionan en PC y ambos celulares a 2–3 m, y el teclado virtual sigue visible en Xiaomi *(prueba con **Key Mapper** queda opcional para Sesión 4)*

---

## Sesión 4 (DVT): Configuración de Botones y Servicio de Comandos
- [ ] Definir transporte de configuración (comparar **BLE GATT + Web Bluetooth** vs modo configuración WiFi exclusivo) y **Matriz de Comandos y Permisos por Canal** en `README.md`
- [ ] Implementar servicio de comandos agnóstico al transporte (`status`, `get_config`, `set_key`, `set_name`, `factory_reset`) + persistencia en NVS con tests `native`

---

## Sesión 5 (DVT): Versionado de Firmware y OTA
- [ ] Agregar versionado semántico de firmware (`FW_VERSION`) expuesto por Serial y comando `status`
- [ ] Implementar actualización **OTA** (definir canal y partición segura en 4 MB) antes de cerrar la carcasa

---

## Sesión 6 (EVT): Especificaciones, Medidas y Carcasa `manillar` en OpenSCAD
- [x] Tomar medidas reales con calibre del circuito actual (`esp32-c3-supermini`, botones, cables/soldaduras) y registrarlas en `docs/CALIBRACION.md`
- [x] Definir especificaciones de la carcasa (diámetro de manillar `Ø 32 mm`, disposición vertical `A/B/C` con USB-C abajo, acceso USB-C abierto, ventana LED azul, tapa a presión con muesca y bisagra izq/der, montura cola de milano con pasacinto `12.5 × 3.0 mm`)
- [x] Diseñar `cad/carcasas/manillar/rider_control_manillar.scad` (`v0.1.0`) usando `cad/proceso/perfiles.scad` (`PLA_04` calibrado para SparkX i7)
- [x] Validar `python scripts/interferencias.py` (`OK: sin interferencias.`), exportar 4 STLs con `scripts/export.py` y publicar `OI-001` con visor 3D en GitHub Pages

---

## Sesión 7 (EVT): Impresión y Prueba en Manillar
- [ ] Imprimir `OI-001`, medir tolerancias con calibre en `docs/CALIBRACION.md` y probar ergonomía real en moto/bici

---

## Sesión 8 (DVT): Robustez de Campo
- [ ] Evaluar resistencia a lluvia/polvo, vibración, sujeción en manillar, alivio de tensión del cable USB y operación con guantes
