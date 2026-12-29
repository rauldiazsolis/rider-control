# Anotaciones y Temas Postergados

Dudas, ideas e investigaciones que surgen durante el desarrollo de `rider-control`.

---

## Por explorar más adelante
- [ ] **Variantes futuras de carcasa:** Evaluar soportes alternativos (espejo, cuadro, tablero auto) una vez validada `manillar`.
- [x] **Realimentación visual (Sesión 2.3):** Usar el LED azul integrado de la placa para indicar estado BLE (advertising / conectado / pulsación): `GPIO 2` en `nodemcu-32s` y `GPIO 8` (activo en `LOW`) en `esp32-c3-supermini`.
- [x] **Nomenclatura de botones (Sesión 2.3):** Desacoplar el nombre físico (`A`, `B`, `C`) de la acción lógica. Mapeo inicial por defecto: `A = Accept (Enter)`, `B = Reject (Escape)`, `C = Back (AC Back)`.
- [x] **Hallazgo HyperOS — Teclado virtual oculto (Redmi Note 12 Pro, HyperOS 1.0.34.0):** Al anunciarse como `HID_KEYBOARD`, WhatsApp y Mensajes ocultaban el teclado en pantalla. Resuelto al migrar a **BLE Gamepad** (`rider-control-gp`, `0x03C4`, PID `0xa112`).
- [x] **Migración a BLE Gamepad (Sesión 3.1):** Validado en Xiaomi Redmi Note 12 Pro (HyperOS 1.0.34.0) y Moto Edge 40 Pro con 3 botones genéricos (`A=BTN1`, `B=BTN2`, `C=BTN3`).
- [ ] **Pulir primera vinculación BLE (DVT):** La primera vinculación pidió diálogo de *"Sincronizar"* y no salió a la primera en Moto Edge 40 Pro; **confirmado** con un disparador de cámara comercial (misma dificultad en Motorola, propio del stack Bluetooth del teléfono). Una vez vinculado reconecta rápido.
- [ ] **Convención del LED azul para ahorro de energía (evaluar en variante con batería):** El disparador comercial deja el LED **encendido/parpadeando desconectado** y **apagado conectado** (para ahorrar batería). Decidir más adelante si mantenemos encendido fijo conectado (mejor feedback al sol en manillar, variante USB) o apagado conectado + destello breve al pulsar (variante batería).
- [ ] **Modos/perfiles HID múltiples (configuración o firmwares distintos):** Explorar soportar **Gamepad**, **Keyboard / atajos de teclado** y **Consumer Control** (multimedia, volumen, back) para operar múltiples apps en vehículos reduciendo distracciones.
- [ ] **Web simulador de delivery (estática, fuera del firmware — evaluar en Sesión 3):** Pantalla `standby` → `pedido entrante` (aceptar/rechazar) → `en tránsito` → `cierre` (entregado / no entregado) para probar el control sin tocar aún apps reales.
- [ ] **Servicio de comandos y configuración (Sesión 6):** Definir interfaz agnóstica al transporte (`status`, `get_config`, `set_key`, `set_name`, `factory_reset`, `enter_config_mode`/OTA) con **Matriz de Comandos y Permisos por Canal** en `README.md`.
  - **Criterio técnico:** la `esp32-c3` comparte una sola radio 2.4 GHz; evitar WiFi AP + BLE HID simultáneos. Comparar **BLE GATT + Web Bluetooth** (preferida en Android Chrome) vs **Captive Portal WiFi exclusivo en modo configuración** (ej. combo al arrancar).
  - **Emulador de delivery:** mantenerlo como HTML estático **fuera** del firmware (local o GitHub Pages) para no consumir Flash/RAM de la C3.
  - **OTA:** por BLE es lento y frágil; si se agrega, aislarlo al modo mantenimiento/WiFi y vigilar tamaño de partición OTA en 4 MB.
- [ ] **Configuración de perfiles:** Comparar Web Bluetooth / BLE GATT vs Web Serial API (si se usa placa con USB-Serial) para remapear los botones `A/B/C`.
- [ ] **Protección ambiental:** Evaluar TPU para membrana/keycaps, o-ring o sellado ante lluvia para uso diario en moto/bici.
- [x] **App auxiliar en Android (Key Mapper / MacroDroid):** Probado con `rider-control-gp`:
  - **Key Mapper** sí captura los botones del Gamepad (y los consume, por eso dejan de llegar a Chrome — esperado).
  - **MacroDroid** no trae trigger nativo para botones de Gamepad y requiere coordenadas para clicks.
  - **Xiaomi HyperOS** no permite impedir por completo que mate el servicio en segundo plano.
  - Decisión: pausar Sesiones 4 y 5 (config/OTA) y avanzar primero con la **carcasa `manillar/`** (Sesión 6 EVT).

