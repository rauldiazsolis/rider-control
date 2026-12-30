# OI-002 — Carcasa `manillar` (`v0.2.0`, EVT)

- **Fecha:** 2026-12-30
- **Impresora / Perfil:** SparkX i7 · **`PLA_04`** (`cad/proceso/perfiles.scad@1.0.0`, nozzle `0.40 mm`, capa `0.20 mm`)
- **Fuente:** [rider_control_manillar.scad](file:///c:/dev/rider-control/cad/carcasas/manillar/rider_control_manillar.scad) (`version_carcasa = "0.2.0"`)
- **Estado de interferencias:** `OK: sin interferencias.` (`scripts/interferencias.py`)
- **Reemplaza a:** [OI-001-carcasa-manillar.md](file:///c:/dev/rider-control/cad/ordenes/OI-001-carcasa-manillar.md) *(inmutable, conservada como historial)*

---

## Cambios respecto a `OI-001` (`v0.1.0`)
- Interior PCB ampliado a **`21.5 × 81.0 mm`** (antes `20.52 × 80.0 mm` medidos, muy justos).
- **Tapa 100% plana en `Z = 0`** → terminación espejo y **0 soportes en todas las piezas**.
- Labio a presión ajustado a la caja nueva con holgura **`0.10 mm`** (más firme).
- **3 teclas pirámide trunca (`3.0 mm` alto)** impresas aparte (cara más chica `8.4 × 8.4 mm` en cama) con **pinchito cuadrado** a presión (`4.1 mm` en agujero `4.4 mm`).
- **Ventana grande (`16.0 × 20.0 mm`)** sobre la `esp32-c3-supermini` para ver el LED azul (o poner acrílico).
- **Marco perimetral `2.2 mm`** en la cara USB-C (`Y-`).
- **Cola de milano 60°** con holgura **`0.45 mm`**, juego vertical **`0.35 mm`** y chaflán de entrada.

---

## Piezas a imprimir (TODO sin soportes)

| Pieza | STL | Cant. | Orientación | Notas |
| :--- | :--- | :---: | :--- | :--- |
| Base carcasa | `cad/carcasas/manillar/stl/carcasa_v0.2.stl` | 1 | `Z = 0` plano · **sin soportes** | Interior `21.5 × 81.0 mm`, marco USB-C `2.2 mm` |
| Tapa (bisagra izquierda) | `cad/carcasas/manillar/stl/tapa_izq_v0.2.stl` | 1 | Invertida en `Z = 0` · **sin soportes** | Cara superior espejo, ventana `16 × 20 mm`, 3 agujeros cuadrados |
| Tapa (bisagra derecha) | `cad/carcasas/manillar/stl/tapa_der_v0.2.stl` | 1 | Invertida en `Z = 0` · **sin soportes** | Opcional si ya elegiste lado |
| Montura `Ø 32 mm` | `cad/carcasas/manillar/stl/montura_v0.2.stl` | 1 | De costado · **sin soportes** | Riel 60° con chaflán, pasacinto `12.5 × 3.0 mm` |
| Tecla pirámide trunca | `cad/carcasas/manillar/stl/tecla_v0.2.stl` | **3** | Cara chica `8.4 mm` en `Z = 0` · **sin soportes** | Encastre a presión en agujero cuadrado de la tapa |

---

## Checklist de validación física
- [ ] La PCB `20 × 80 mm` entra holgada y derecha con la cinta doble faz.
- [ ] La ficha USB-C entra bien por la ventana con marco de `2.2 mm`.
- [ ] La ventana grande permite ver cómodo el LED azul.
- [ ] La tapa queda lisa espejo y cierra más firme sobre la carcasa.
- [ ] Las 3 teclas pirámide trunca encastran firmes (sin pegamento) y mantienen el buen click.
- [ ] La montura desliza suave hasta el tope en la cola de milano 60°.
- [ ] Anotar medidas reales en [CALIBRACION.md](file:///c:/dev/rider-control/docs/CALIBRACION.md).
