# Calibración y Medidas Reales (`rider-control`)

> Registro de mediciones con calibre y tolerancias validadas en impresora FDM.
> Semilla inicial tomada de `ai-cad-bootcamp-peky` (`taller/CALIBRACION.md`); actualizar con las mediciones propias de este proyecto.

## Componentes electrónicos
| Componente | Medida real | Notas |
| :--- | :--- | :--- |
| `esp32-c3-supermini` | *Pendiente verificar* | Confirmar ubicación USB-C, botón BOOT/RESET y altura de pines |
| `nodemcu-32s` | *Pendiente verificar* | Solo si se usa como prototipo intermedio |
| `switch_6x6` | *Pendiente verificar* | Altura de vástago y huella PCB/protoboard |

## Impresión FDM / Tolerancias
| Parámetro | Valor inicial | Validación |
| :--- | :--- | :--- |
| `$profile_eps` | `0.2 mm` | Base heredada de `perfiles.scad` |
| Holgura encastre | *Pendiente medir en OI-001* | Actualizar tras primera impresión |

