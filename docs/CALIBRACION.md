# Calibración y Medidas Reales (`rider-control`)

> Registro de mediciones con calibre y tolerancias validadas en impresora FDM (**SparkX i7**, perfil `PLA_04` en `cad/proceso/perfiles.scad`).

## Componentes electrónicos (medidos 2026-12-29)
| Componente | Medida real | Notas |
| :--- | :--- | :--- |
| PCB perfboard completa | `20.0 × 80.0 mm` | Serigrafía `20*80MM`, con `esp32-c3-supermini` y 3 pulsadores soldados |
| Altura total interna | `13.5 mm` | Desde el fondo interior hasta el tope de los botones (incluye `~2.0 mm` estimados de cinta doble faz) |
| Centro botón 1 (más lejano al USB-C) | `10.5 mm` | Medido desde el borde opuesto al USB-C, centrado en los `20 mm` |
| Paso entre botones | `16.5 mm` | Centros en `10.5`, `27.0` y `43.5 mm` desde el borde opuesto al USB-C |
| Conector USB-C | Retraído hacia adentro | Cara `Y-` abierta para permitir la entrada de la ficha USB-C con su cubierta |
| `esp32-c3-supermini` | Montada en extremo USB-C | LED azul integrado en la cara superior, visible mediante ventana en tapa |

## Montura y manillar (especificaciones iniciales `OI-001`)
| Parámetro | Valor inicial | Notas |
| :--- | :--- | :--- |
| Diámetro manillar | `32.0 mm` | Sin abrazadera impresa |
| Pasacinto | `12.5 × 3.0 mm` | Pensado para abrazadera metálica (compatible con precintos) |
| Orientación | Vertical (`80 mm` en `Y`) | USB-C hacia abajo (`Y-`) |

## Impresión FDM / Tolerancias (`cad/proceso/perfiles.scad`)
| Parámetro | Valor inicial | Validación |
| :--- | :--- | :--- |
| `$profile_eps` | `0.2 mm` | Base de `perfiles.scad` |
| `holgura_deslizante` (`PLA_04`) | `0.25 mm` | En `OI-001` resultó justa para cola de milano 45°; en `OI-002` se usa `0.45 mm` + ángulo 60° |
| `holgura_presion` (`PLA_04`) | `0.20 mm` | En `OI-001` la tapa quedó algo floja; en `OI-002` se baja a `0.10 mm` |
| `nozzle` (`PLA_04`) | `0.40 mm` | Pared mínima 3–4 perímetros (`1.2–1.6 mm`) |

## Resultados reales `OI-001` (`v0.1.0`, 2026-12-30)
| Ítem | Resultado | Ajuste para `OI-002` (`v0.2.0`) |
| :--- | :--- | :--- |
| Acción botones | **Excelente** (click nítido) | Mantener geometría de bisagra viva y émbolo |
| Ancho interior PCB | `20.52 mm` medidos (muy justo) | Subir a **`21.5 mm`** interior |
| Largo interior PCB | `80.0 mm` medidos (justo) | Subir a **`81.0 mm`** interior |
| Cara superior tapa | Mala terminación por `relieve_tecla = 1.0` sobre soporte | Tapa 100% plana contra cama (`relieve_tecla = 0`) + **3 teclas pirámide trunca** aparte (`3.0 mm`) con pinchito cuadrado |
| Ventana LED | Agujero chico sin verificar | Ventana grande (`16 × 20 mm`) sobre la `esp32-c3-supermini` |
| Cara USB-C | Totalmente abierta | Agregar **marco perimetral `2.2 mm`** |
| Cola de milano | Se trabó a mitad (`45°`, `0.25 mm`) | Abrir ángulo a **`60°`**, holgura **`0.45 mm`**, juego vertical **`0.35 mm`** y chaflán de entrada |
