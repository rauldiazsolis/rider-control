# Anotaciones y Temas Postergados

Dudas, ideas e investigaciones que surgen durante el desarrollo de `rider-control`.

---

## Por explorar más adelante
- [ ] **Variantes futuras de carcasa:** Evaluar soportes alternativos (espejo, cuadro, tablero auto) una vez validada `manillar`.
- [ ] **Realimentación visual (Sesión 2.3):** Usar el LED azul integrado de la placa para indicar estado BLE (advertising / conectado / pulsación): `GPIO 2` en `nodemcu-32s` y `GPIO 8` (activo en `LOW`) en `esp32-c3-supermini`.
- [ ] **Nomenclatura de botones (Sesión 2.3):** Desacoplar el nombre físico (`A`, `B`, `C`) de la acción lógica. Mapeo inicial por defecto: `A = Accept (Enter)`, `B = Reject (Escape)`, `C = Back (AC Back)`.
- [ ] **Hallazgo HyperOS — Teclado virtual oculto (Redmi Note 12 Pro, HyperOS 1.0.34.0):** Al anunciarse como `HID_KEYBOARD`, WhatsApp y Mensajes ocultan el teclado en pantalla independientemente de *"Usar teclado en pantalla"*.
- [ ] **Migración a BLE Gamepad (evaluar en Sesión 3):** Presentar el dispositivo como **Gamepad** (con botones sin significado por omisión: `A`, `B`, `C`) para no interferir con el teclado en pantalla de Android y funcionar limpio con **Key Mapper** y con la Gamepad API del navegador.
- [ ] **Web simulador de delivery (estática, fuera del firmware — evaluar en Sesión 3):** Pantalla `standby` → `pedido entrante` (aceptar/rechazar) → `en tránsito` → `cierre` (entregado / no entregado) para probar el control sin tocar aún apps reales.
- [ ] **Servicio de comandos y configuración (Sesión 6):** Definir interfaz agnóstica al transporte (`status`, `get_config`, `set_key`, `set_name`, `factory_reset`, `enter_config_mode`/OTA) con **Matriz de Comandos y Permisos por Canal** en `README.md`.
  - **Criterio técnico:** la `esp32-c3` comparte una sola radio 2.4 GHz; evitar WiFi AP + BLE HID simultáneos. Comparar **BLE GATT + Web Bluetooth** (preferida en Android Chrome) vs **Captive Portal WiFi exclusivo en modo configuración** (ej. combo al arrancar).
  - **Emulador de delivery:** mantenerlo como HTML estático **fuera** del firmware (local o GitHub Pages) para no consumir Flash/RAM de la C3.
  - **OTA:** por BLE es lento y frágil; si se agrega, aislarlo al modo mantenimiento/WiFi y vigilar tamaño de partición OTA en 4 MB.
- [ ] **Configuración de perfiles:** Comparar Web Bluetooth / BLE GATT vs Web Serial API (si se usa placa con USB-Serial) para remapear los botones `A/B/C`.
- [ ] **Protección ambiental:** Evaluar TPU para membrana/keycaps, o-ring o sellado ante lluvia para uso diario en moto/bici.
- [ ] **App auxiliar en Android (si aplica):** Por ahora se delega en **Key Mapper** para no justificar un Servicio de Accesibilidad propio.

