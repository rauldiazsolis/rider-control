# OI-001 — Carcasa `manillar` (`v0.1.0`, EVT)

- **Fecha:** 2026-12-29
- **Impresora / Perfil:** SparkX i7 · **`PLA_04`** (`cad/proceso/perfiles.scad@1.0.0`, nozzle `0.40 mm`, capa `0.20 mm`)
- **Fuente:** [rider_control_manillar.scad](file:///c:/dev/rider-control/cad/carcasas/manillar/rider_control_manillar.scad) (`version_carcasa = "0.1.0"`)
- **Estado de interferencias:** `OK: sin interferencias.` (`scripts/interferencias.py`)

---

## Piezas a imprimir

| Pieza | STL | Cant. | Orientación / Soportes | Notas |
| :--- | :--- | :---: | :--- | :--- |
| Base carcasa | `cad/carcasas/manillar/stl/carcasa_v0.1.stl` | 1 | `Z = 0` plano · **sin soportes** | Cara USB-C abierta, canal cola de milano abajo |
| Tapa (bisagra izquierda) | `cad/carcasas/manillar/stl/tapa_izq_v0.1.stl` | 1 | Invertida en `Z = 0` · **soporte mínimo** bajo cara plana por relieve `1.0 mm` (o `relieve_tecla=0` sin soportes) | 3 teclas *cantilever*, labio a presión, ventana LED |
| Tapa (bisagra derecha) | `cad/carcasas/manillar/stl/tapa_der_v0.1.stl` | 1 | Invertida en `Z = 0` · igual que `tapa_izq` | Comparar tacto con `tapa_izq` |
| Montura `Ø 32 mm` | `cad/carcasas/manillar/stl/montura_v0.1.stl` | 1 | De costado (eje tubo en Z) · **sin soportes** | Pasacinto `12.5 × 3.0 mm` para abrazadera metálica |

---

## Parámetros recomendados de laminado (`PLA_04`)
- Altura de capa: `0.20 mm`
- Paredes / perímetros: `4` (`1.6 mm` en carcasa)
- Relleno: `20–25%` giroide o grilla (especialmente firme en `montura`)
- Soportes: desactivados en `carcasa` y `montura`; en `tapa_*`, soporte normal/árbol solo desde la cama si se mantiene `relieve_tecla = 1.0`.

---

## Checklist de validación física (completar en Sesión 7)
- [ ] La PCB `20 × 80 mm` entra sin forzar (con cinta doble faz `~2 mm`).
- [ ] La ficha USB-C con su funda entra limpia por la cara abierta `Y-`.
- [ ] El LED azul es visible por la ventana de la tapa.
- [ ] La tapa cierra a presión y abre fácil con la muesca.
- [ ] Dureza y retorno de las 3 teclas: comparar **`tapa_izq`** vs **`tapa_der`**.
- [ ] Encastre cola de milano (`carcasa` ↔ `montura`): firme, alineado con el botón `C`.
- [ ] Abrazadera metálica pasa por el pasacinto `12.5 × 3.0 mm` y abraza bien el manillar `Ø 32 mm`.
- [ ] Anotar medidas y ajustes reales en [CALIBRACION.md](file:///c:/dev/rider-control/docs/CALIBRACION.md).

