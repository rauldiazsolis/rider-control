# Reglas de Trabajo — `rider-control` (`AGENTS.md`)

> Reglas combinadas del flujo de firmware/testing (`semaforo_tek002`) y del flujo CAD/FDM (`ai-cad-bootcamp-peky`).

## 1. Proceso y Continuidad
1. **Continuidad entre sesiones:** Al iniciar, leer `docs/PLAN_PROYECTO.md` (y `docs/CALIBRACION.md` si se trabaja en CAD) para retomar desde el último punto pendiente sin reexplicar contexto.
2. **Revisión antes de cerrar:** No marcar una etapa o sesión como `[x]` hasta revisarla juntos y recibir confirmación explícita.
3. **Consistencia:** Antes de cerrar cada paso de firmware, verificar `pio test -e native` y `pio run` (cuando exista `platformio.ini`). Antes de cerrar un paso CAD, correr `python scripts/interferencias.py` y `python scripts/check_stl.py` (al exportar).
4. **Ritmo incremental con 2 cierres:**
   - **Fase de Diseño (antes de tocar código o `.scad`):** Resolver dudas e iterar sobre un `implementation_plan.md` (`RequestFeedback: true`) acotado **únicamente al próximo punto/sub-etapa pendiente** hasta recibir aprobación explícita.
   - **Cierre 1 — Técnico:** Implementar + verificar e iterar sobre la revisión y pruebas físicas/impresión. Al aprobar (*"cerrar"* / *"cierre 1"*), commit junto con `docs/PLAN_PROYECTO.md`.
   - **Cierre 2 — Proceso y Reglas:** Iterar sobre mejoras a `AGENTS.md`, `docs/ANOTACIONES.md` o `docs/CALIBRACION.md` hasta aprobar y commitear (si hubo cambios).
5. **Criterio técnico honesto:** Señalar con franqueza problemas técnicos (costos, límites de hardware, tolerancias, seguridad) o alternativas más simples.
6. **Flujo Git por sesión:** Trabajar cada sesión en su propia rama (`feat/sesion-N-...`, `fix/...`, `docs/...`) desde `main` y hacer merge local (o PR) a `main` al cerrarla.
7. **Separación de documentos:**
   - `docs/PLAN_PROYECTO.md`: hoja de ruta por fases (`POC → EVT → DVT → PVT → MP`) y checklist.
   - `docs/ANOTACIONES.md`: dudas o temas postergados.
   - `docs/CALIBRACION.md`: medidas reales con calibre y tolerancias FDM.
   - `AGENTS.md`: reglas activas de proceso, firmware y CAD para la IA.

## 2. Arquitectura y Estilo C++ (Firmware)
8. **Organización por dominio en `src/`:** Agrupar por función (`src/entrada/`, `src/control/`, `src/hid/`) con prefijos claros, y aislar los adaptadores físicos en `src/mcu/`.
9. **Arquitectura en capas (HAL + 3 etapas):**
   - Dominio y controladores en C++ puro, sin `#include <Arduino.h>` ni llamadas directas a pines, `millis` o `Serial`.
   - Interfaces HAL (`*_hardware.h`) y ciclo explícito **Leer → Actualizar → Aplicar**.
   - **Ejecución no bloqueante:** ningún `tick()` ni `loop()` usa `delay()` ni `while` de espera.
10. **Estilo C++ compacto:** `#pragma once`, adaptadores/mocks simples *header-only*, *early returns*, `enum class` despachados con `switch`, evitar `std::string` en dominio y mutaciones con efectos secundarios dentro de condiciones `if`.
11. **Seguridad y permisos:** Si en el futuro se agrega un canal de configuración (Serial/BLE/Web), mantener una tabla **Matriz de Comandos y Permisos por Canal** en `README.md` y restringir acciones sensibles al canal físico/de proximidad.

## 3. Pirámide de Testing (Firmware)
12. **Tres niveles + regresión manual:**
    - **Unitario (`pio test -e native`):** lógica pura en PC sin placa.
    - **Integración con Mocks (`pio test -e native`):** controlador + `*Mock` en memoria bajo `test/`.
    - **E2E (`wokwi-cli`):** cuando exista `diagram.json` y aplique al hardware.
    - **Checklist de regresión en pruebas manuales:** al pedir validación física, sugerir además puntos de verificación relacionados con los archivos tocados (persistencia, bordes, interacciones con otros botones/modos).

## 4. Diseño CAD Programático (OpenSCAD + BOSL2) y Fabricación FDM
13. **Fases físicas y trazabilidad:** Avanzar por **POC → EVT → DVT → PVT → MP**. Cada carcasa/variante del mismo hardware vive en `cad/carcasas/<variante>/` con su `version_<pieza>` (`/* [Hidden] */`) y STL `<pieza>_vMAJOR.MINOR.stl`. Lo publicado es inmutable.
14. **Autonomía (vendorización):** Ningún `use`/`include` apunta fuera de `rider-control`. Los componentes base en `cad/comun/` y `cad/proceso/perfiles.scad` son copias locales con cabecera indicando su origen.
15. **Reglas OpenSCAD:**
    - Cama y origen: toda pieza imprimible apoya en `Z = 0`; conjunto centrado en `(0, 0)` en X/Y.
    - Sin caras coplanares (`$profile_eps = 0.2`): en `difference()`, todo corte excede `2 * $profile_eps`; en `union()`, toda pieza apoyada penetra `$profile_eps`.
    - Gotcha BOSL2: dentro de `cuboid(..., anchor=BOTTOM)` el origen de hijos es el centro, no `Z = 0`.
    - Cero números mágicos: decisiones en Customizer (`/* [Grupo] */`, `// [min:paso:max]`); medidas físicas y constantes en `/* [Hidden] */` o `perfiles.scad`.
    - Estructura: `1. Imports` (`include` antes de `use`) → `2. Customizer` → `3. /* [Hidden] */` → `4. Módulos/Funciones puras` → `5. Layout`.
    - Texto FDM: `"Liberation Sans:style=Bold"`, tamaño `>= 4.0 mm`, trazo `>= 0.8 mm`. En cara de la cama: deboss espejado + `offset(delta=...)`.
16. **Verificación geométrica:**
    - **Fase 1 (Diseño):** trabajar solo en `.scad`. Cerrar iteraciones corriendo `python scripts/interferencias.py <archivo.scad>`.
    - **Fase 2 (Exportación):** exportar STL con `python scripts/export.py` (verifica estanqueidad, binario y `Zmin = 0.00`).
    - **Intentos y calibración:** registrar medidas reales (y también intentos fallidos) en `docs/CALIBRACION.md` / `cad/ordenes/`.

