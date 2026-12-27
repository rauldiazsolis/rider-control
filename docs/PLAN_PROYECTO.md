# Plan del Proyecto — `rider-control`

Hoja de ruta unificada (Firmware + Mecánica 3D) organizada por fases: **POC → EVT → DVT → PVT → MP**.

---

## Progreso General

- [x] **Sesión 1 (POC):** Evaluación de hardware y transporte Android (`esp32-c3-supermini` vs `nodemcu-32s` vs `esp32-s3`)
- [x] **Sesión 2 (POC):** Esqueleto PlatformIO (`native` + placa elegida) y dominio de 3 botones con tests
- [ ] **Sesión 3 (POC):** Prueba de concepto de comunicación con Android (validar acciones reales en apps objetivo)
- [ ] **Sesión 4 (EVT):** Diseño mecánico paramétrico `cad/carcasas/manillar/` (OpenSCAD + BOSL2) e interferencias
- [ ] **Sesión 5 (EVT):** Primera impresión 3D, montaje y prueba real en manillar (moto/bicicleta)
- [ ] **Sesión 6 (DVT):** Configuración de mapeos de botones (sin WiFi/AP — evaluar Web Serial / BLE / perfil en NVS)
- [ ] **Sesión 7 (DVT):** Robustez física (estanqueidad/lluvia, cableado/tensión USB, vibración, ergonomía con guantes)

---

## Sesión 1 (POC): Evaluación de hardware y transporte Android
**Objetivo:** Determinar hasta dónde se puede llegar con el hardware disponible (`esp32-c3-supermini` y `nodemcu-32s`) considerando que la `esp32-c3` cuesta 3–5× menos que la `esp32-s3`.

> **Punto técnico clave a verificar:** `esp32-c3-supermini` tiene USB-Serial/JTAG nativo, **no** USB-OTG HID nativo. Comparar con datos reales:
> - **Vía A (`esp32-c3-supermini`):** USB-Serial (requiere app puente en Android) vs **BLE HID** (teclado/consumer/gamepad Bluetooth sin app extra, pero requiere evaluar alimentación por USB solo para energía + emparejamiento).
> - **Vía B (`nodemcu-32s`):** prototipo inicial con BLE HID si hace falta avanzar antes de conseguir S3.
> - **Vía C (`esp32-s3-supermini` / `RP2040-Zero` / `ATmega32U4`):** USB HID nativo directo (plug-and-play en Android, cero app puente, cero BLE).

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

## Sesión 3 (POC): Comunicación Real con Android
- [ ] Implementar adaptador `src/mcu/` según la vía elegida en Sesión 1 y validar control real sobre el teléfono Android

---

## Sesión 4 (EVT): Carcasa `manillar` en OpenSCAD
- [ ] Adaptar componentes de `cad/comun/` (placa elegida, `switch_6x6`, `montura_manillar`, `keycap`) y diseñar `cad/carcasas/manillar/`
- [ ] Validar `python scripts/interferencias.py` sin interferencias no declaradas y exportar STL con `scripts/export.py`

---

## Sesión 5 (EVT): Impresión y Prueba en Manillar
- [ ] Imprimir `OI-001`, medir tolerancias con calibre en `docs/CALIBRACION.md` y probar ergonomía real en moto/bici

---

## Sesión 6 (DVT): Configuración de Botones
- [ ] Definir y construir método de configuración de perfiles/mapeos (Web Serial / BLE / NVS) sin agregar WiFi ni AP innecesarios

---

## Sesión 7 (DVT): Robustez de Campo
- [ ] Evaluar resistencia a lluvia/polvo, vibración, sujeción en manillar, alivio de tensión del cable USB y operación con guantes

