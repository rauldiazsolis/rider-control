# `rider-control`

Control físico de **3 botones** para facilitar el uso de aplicaciones móviles de conducción y reparto (Uber, DiDi, PedidosYa y similares) en Android.

- **Objetivo inicial:** variante montable en **manillar de moto o bicicleta**, priorizando bajo costo, ergonomía y operación segura sin tocar la pantalla del teléfono.
- **Metodología:** combina arquitectura HAL + testing `native`/Wokwi (proveniente de `semaforo_tek002`) con diseño paramétrico OpenSCAD + validación FDM `POC → EVT → DVT → PVT → MP` (proveniente de `ai-cad-bootcamp-peky`).

## Estructura

```text
rider-control/
├── AGENTS.md              # Reglas de proceso, firmware y CAD/FDM
├── docs/
│   ├── PLAN_PROYECTO.md   # Hoja de ruta y checklist por sesiones
│   ├── ANOTACIONES.md     # Dudas y temas postergados
│   └── CALIBRACION.md     # Medidas reales con calibre y tolerancias FDM
├── src/                   # Firmware C++ (entrada/, control/, hid/, mcu/)
├── test/                  # Tests unitarios/integración (native) y e2e/
├── cad/
│   ├── proceso/           # perfiles.scad congelado del proyecto
│   ├── comun/             # Componentes vendorizados (switch_6x6, montura, keycap, etc.)
│   ├── carcasas/          # Variantes para el mismo hardware (ej. manillar/)
│   └── ordenes/           # Órdenes de impresión (OI-001-...)
└── scripts/               # check_stl.py, interferencias.py, export.py
```

## Seguimiento

Ver [docs/PLAN_PROYECTO.md](docs/PLAN_PROYECTO.md).

