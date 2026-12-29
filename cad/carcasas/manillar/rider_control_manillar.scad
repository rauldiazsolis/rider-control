// =============================================================================
// rider-control — Carcasa para manillar (v0.1.0, EVT / OI-001)
// Diseño paramétrico en 3 piezas imprimibles (PLA_04 calibrado en SparkX i7):
//   1. carcasa : alojamiento PCB 20x80 mm, cara USB-C abierta, canal cola de milano
//   2. tapa    : encastre a presión (0 tornillos), 3 botones cantilever, ventana LED
//   3. montura : base manillar Ø32 mm con pasacinto para abrazadera metálica
// =============================================================================

// 1. Imports (include antes de use)
include <BOSL2/std.scad>
include <../../proceso/perfiles.scad>

// 2. Customizer
/* [Vista y Perfil] */
vista = "ensamble"; // [ensamble, carcasa, tapa, montura, cuerpo]
perfil_material = "PLA_04"; // [PLA_04, PETG_04, ASA_04]

/* [Botones en Tapa] */
lado_bisagra = "izquierda"; // [izquierda, derecha]
espesor_bisagra = 1.0; // [0.6:0.1:2.0]
ranura_tecla = 1.0; // [0.6:0.1:1.6]
relieve_tecla = 1.0; // [0:0.2:2.5]

/* [Montura Manillar] */
d_manillar = 32.0; // [22.2:0.2:35.0]
pasacinto_ancho = 12.5; // [5.0:0.5:18.0]
pasacinto_alto = 3.0; // [1.5:0.5:5.0]

/* [Circuito Real] */
pcb_alto_total = 13.5; // [8.0:0.5:20.0]

// 3. Constantes y medidas reales (docs/CALIBRACION.md)
/* [Hidden] */
version_carcasa = "0.1.0";
cuerpo = ""; // Usado por scripts/interferencias.py con vista = "cuerpo"

$fn = 48;

// Holguras del perfil seleccionado
holgura_desl = profile_holgura_deslizante(perfil_material);
holgura_pres = profile_holgura_presion(perfil_material);
nozzle       = profile_nozzle(perfil_material);

// PCB perfboard real (medida 2026-12-29)
pcb_ancho     = 20.0; // eje X
pcb_largo     = 80.0; // eje Y (USB-C hacia Y-)
pcb_espesor   = 1.6;
cinta_espesor = 2.0;  // cinta doble faz bajo la PCB (incluida en pcb_alto_total)

// Centros de botones A, B, C desde el borde Y+ (opuesto al USB-C)
btn_borde_y   = 10.5;
btn_paso_y    = 16.5;
btn_ys        = [for (i = [0:2]) pcb_largo / 2 - (btn_borde_y + i * btn_paso_y)];
btn_cuerpo    = 6.0;
btn_vastago_d = 3.0;
btn_vastago_h = pcb_alto_total - cinta_espesor - pcb_espesor - 3.5;

// Carcasa exterior derivada
pared         = nozzle * 4;     // 1.6 mm (4 perímetros)
piso          = 4.0;            // deja 2.2 mm sólidos sobre el canal cola de milano
int_ancho     = pcb_ancho + 2 * holgura_desl;
int_largo     = pcb_largo + 2 * holgura_desl;
ext_ancho     = int_ancho + 2 * pared;
ext_largo     = int_largo + 2 * pared;
ext_alto      = piso + pcb_alto_total; // borde superior donde apoya la tapa
radio_ext     = 2.0;

// Apertura USB-C (Y- prácticamente abierta)
usbc_abertura_w = int_ancho - 2.0;
usbc_abertura_h = pcb_alto_total;

// Tapa a presión
tapa_espesor   = 2.0;
labio_alto     = 2.4;
labio_espesor  = nozzle * 3;    // 1.2 mm
holgura_tapa_z = 0.15;          // juego entre émbolo y vástago del switch

// Geometría de teclas cantilever
tecla_largo_y  = 13.5;
tecla_ancho_x  = int_ancho - 4.0;
bisagra_largo  = 3.0;
embolo_d       = 5.0;

// Ventana LED azul (zona ESP32-C3 SuperMini cerca de USB-C)
led_y = -pcb_largo / 2 + 16.0;
led_d = 4.0;

// Muesca de apertura para uña/destornillador
muesca_w = 8.0;
muesca_d = 2.0;
muesca_h = 1.6;

// Cola de milano (encastre carcasa <-> montura)
dovetail_ancho = 12.0;
dovetail_alto  = 1.8;
dovetail_largo = 36.0;          // largo del encastre desde Y-
recorte_riel   = 0.15;          // juego vertical

// Montura para manillar (tubo horizontal en X, alineado con el botón más cercano al ESP32)
montura_largo      = dovetail_largo;
montura_ancho      = ext_ancho + 2.0;
espesor_cresta     = 6.4;
abrazadera_bajada  = 6.0;
y_centro_montura   = btn_ys[2];
dovetail_largo_canal = (y_centro_montura + montura_largo / 2) - (-ext_largo / 2);

// 4. Funciones y módulos puros
function cuerpos() = ["carcasa", "tapa", "montura", "pcb_dummy"];

// Pares con interferencia esperada (ninguno en v0.1.0 gracias a holguras)
function interferencias_permitidas() = [];

// Canal hembra cola de milano en la base de la carcasa (abierto hacia Y-, tope alineado con botón C)
module canal_cola_milano() {
    w_boca  = dovetail_ancho - 2 * dovetail_alto + 2 * holgura_desl;
    w_techo = dovetail_ancho + 2 * holgura_desl;
    l_canal = dovetail_largo_canal + holgura_desl;

    translate([0, -ext_largo / 2 + l_canal / 2 - $profile_eps, -$profile_eps])
        rotate([90, 0, 0])
            linear_extrude(height = l_canal + 2 * $profile_eps, center = true)
                polygon([
                    [-w_boca / 2,  0],
                    [ w_boca / 2,  0],
                    [ w_techo / 2, dovetail_alto + $profile_eps],
                    [-w_techo / 2, dovetail_alto + $profile_eps]
                ]);
}

// Base de la carcasa (apoya en Z = 0)
module pieza_carcasa() {
    difference() {
        // Cuerpo exterior
        cuboid([ext_ancho, ext_largo, ext_alto],
               rounding = radio_ext, edges = "Z", anchor = BOTTOM);

        // Cavidad interior para PCB
        translate([0, 0, piso])
            cuboid([int_ancho, int_largo, pcb_alto_total + $profile_eps],
                   anchor = BOTTOM);

        // Cara USB-C (Y-) prácticamente abierta hasta arriba
        translate([0, -ext_largo / 2 + pared / 2 - $profile_eps, piso])
            cuboid([usbc_abertura_w, pared + 2 * $profile_eps, usbc_abertura_h + $profile_eps],
                   anchor = BOTTOM);

        // Canal hembra cola de milano en la base
        canal_cola_milano();

        // Muesca de apertura en borde superior derecho (zona media)
        translate([ext_ancho / 2 - muesca_d / 2 + $profile_eps,
                   pcb_largo / 2 - 4.0,
                   ext_alto - muesca_h])
            cuboid([muesca_d + $profile_eps, muesca_w, muesca_h + $profile_eps],
                   anchor = BOTTOM);
    }
}

// Tapa en coordenadas de ensamble (cara superior en Z = ext_alto + tapa_espesor)
module pieza_tapa_ensamble() {
    dir_b = (lado_bisagra == "izquierda") ? -1 : 1; // lado unido a la tapa
    z_base_tapa = ext_alto;
    z_techo_tapa = ext_alto + tapa_espesor;

    difference() {
        union() {
            // Placa superior
            translate([0, 0, z_base_tapa])
                cuboid([ext_ancho, ext_largo, tapa_espesor],
                       rounding = radio_ext, edges = "Z", anchor = BOTTOM);

            // Labio perimetral a presión (entra dentro de la cavidad de la carcasa)
            translate([0, 0, z_base_tapa - labio_alto + $profile_eps])
                difference() {
                    cuboid([int_ancho - 2 * holgura_pres,
                            int_largo - 2 * holgura_pres,
                            labio_alto + $profile_eps],
                           anchor = BOTTOM);
                    // Hueco interior del labio
                    translate([0, 0, -$profile_eps])
                        cuboid([int_ancho - 2 * holgura_pres - 2 * labio_espesor,
                                int_largo - 2 * holgura_pres - 2 * labio_espesor,
                                labio_alto + 3 * $profile_eps],
                               anchor = BOTTOM);
                    // Abrir el labio en la cara USB-C (Y-) para no estorbar la ficha
                    translate([0, -int_largo / 2, -$profile_eps])
                        cuboid([usbc_abertura_w + 2 * $profile_eps,
                                2 * labio_espesor + 2 * $profile_eps,
                                labio_alto + 3 * $profile_eps],
                               anchor = BOTTOM);
                }

            // 3 émbolos bajo el centro de cada tecla (apoyan sobre el vástago del switch)
            embolo_h = holgura_tapa_z;
            for (yb = btn_ys) {
                translate([0, yb, z_base_tapa - embolo_h + $profile_eps])
                    cyl(h = embolo_h + $profile_eps, d = embolo_d, anchor = BOTTOM);
            }

            // Relieve superior de las 3 teclas (facilita pulsación con guantes)
            if (relieve_tecla > 0) {
                for (yb = btn_ys) {
                    translate([0, yb, z_techo_tapa - $profile_eps])
                        cuboid([tecla_ancho_x - 2.0, tecla_largo_y - 2.0, relieve_tecla + $profile_eps],
                               chamfer = min(0.5, relieve_tecla * 0.4), edges = "Z",
                               anchor = BOTTOM);
                }
            }
        }

        // Ranuras en U alrededor de las 3 teclas cantilever
        for (yb = btn_ys) {
            x_min = -tecla_ancho_x / 2;
            x_max =  tecla_ancho_x / 2;
            x_libre = (dir_b < 0) ? x_max : x_min;

            // Ranura superior (Y+)
            translate([0, yb + tecla_largo_y / 2 + ranura_tecla / 2, z_base_tapa - $profile_eps])
                cuboid([tecla_ancho_x + ranura_tecla, ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);
            // Ranura inferior (Y-)
            translate([0, yb - tecla_largo_y / 2 - ranura_tecla / 2, z_base_tapa - $profile_eps])
                cuboid([tecla_ancho_x + ranura_tecla, ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);
            // Ranura lado libre (X opuesto a la bisagra)
            translate([x_libre - dir_b * ranura_tecla / 2, yb, z_base_tapa - $profile_eps])
                cuboid([ranura_tecla, tecla_largo_y + 2 * ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);

            // Rebaje inferior en la raíz (bisagra viva de espesor_bisagra)
            if (espesor_bisagra < tapa_espesor) {
                x_bis = dir_b * (tecla_ancho_x / 2 - bisagra_largo / 2);
                translate([x_bis, yb, z_base_tapa - $profile_eps])
                    cuboid([bisagra_largo, tecla_largo_y + $profile_eps,
                            (tapa_espesor - espesor_bisagra) + $profile_eps],
                           anchor = BOTTOM);
            }
        }

        // Ventana circular para el LED azul de la ESP32-C3
        translate([0, led_y, z_base_tapa - $profile_eps])
            cyl(h = tapa_espesor + 2 * $profile_eps, d = led_d, anchor = BOTTOM);
    }
}

// Montura para manillar Ø32 mm (tubo en eje X, riel macho arriba en Z)
module pieza_montura_ensamble() {
    r_man = d_manillar / 2;
    w_boca = dovetail_ancho - 2 * dovetail_alto;
    z_tope_tubo = -espesor_cresta; // la cara superior del riel entra en Z=0..dovetail_alto
    z_centro_tubo = z_tope_tubo - r_man;
    y_centro_mont = y_centro_montura;

    translate([0, y_centro_mont, 0])
        difference() {
            union() {
                // Bloque silla del manillar (eje del tubo = X)
                translate([0, 0, z_tope_tubo - abrazadera_bajada])
                    cuboid([montura_ancho, montura_largo, espesor_cresta + abrazadera_bajada],
                           anchor = BOTTOM);

                // Riel macho cola de milano (entra en canal_cola_milano de la carcasa)
                translate([0, 0, -$profile_eps])
                    rotate([90, 0, 0])
                        linear_extrude(height = montura_largo - 2 * $profile_eps, center = true)
                            polygon([
                                [-w_boca / 2,        0],
                                [ w_boca / 2,        0],
                                [ dovetail_ancho / 2, dovetail_alto - recorte_riel + $profile_eps],
                                [-dovetail_ancho / 2, dovetail_alto - recorte_riel + $profile_eps]
                            ]);
            }

            // Arco cilíndrico del manillar (eje X)
            translate([0, 0, z_centro_tubo])
                rotate([0, 90, 0])
                    cyl(h = montura_ancho + 2 * $profile_eps, d = d_manillar, anchor = CENTER);

            // Pasacinto a lo largo de Y para abrazadera metálica (o precinto)
            translate([0, 0, z_tope_tubo + 1.2])
                cuboid([pasacinto_ancho, montura_largo + 2 * $profile_eps, pasacinto_alto],
                       anchor = BOTTOM);
        }
}

// Dummy del circuito real para verificar que nada choque
module dummy_pcb() {
    z_pcb = piso + cinta_espesor;
    // Placa perfboard 20x80 mm
    color("#2E7D32")
    translate([0, 0, z_pcb])
        cuboid([pcb_ancho, pcb_largo, pcb_espesor], anchor = BOTTOM);

    // 3 pulsadores táctiles 6x6 mm
    for (yb = btn_ys) {
        color("#37474F")
        translate([0, yb, z_pcb + pcb_espesor - $profile_eps])
            cuboid([btn_cuerpo, btn_cuerpo, 3.5 + $profile_eps], anchor = BOTTOM);
        color("#212121")
        translate([0, yb, z_pcb + pcb_espesor + 3.5 - $profile_eps])
            cyl(h = max(0.5, btn_vastago_h) + $profile_eps, d = btn_vastago_d, anchor = BOTTOM);
    }

    // ESP32-C3 SuperMini en extremo USB-C (Y-)
    color("#1565C0")
    translate([0, -pcb_largo / 2 + 12.5, z_pcb + pcb_espesor - $profile_eps])
        cuboid([18.0, 22.5, 4.5 + $profile_eps], anchor = BOTTOM);
}

// Despachador de cuerpos en posición de ensamble (SPOT)
module cuerpo(nombre) {
    if (nombre == "carcasa")      pieza_carcasa();
    else if (nombre == "tapa")    pieza_tapa_ensamble();
    else if (nombre == "montura") pieza_montura_ensamble();
    else if (nombre == "pcb_dummy") dummy_pcb();
}

// 5. Layout / Vistas
if (vista == "ensamble") {
    color("#455A64") cuerpo("carcasa");
    color("#ECEFF1", 0.92) cuerpo("tapa");
    color("#37474F") cuerpo("montura");
    cuerpo("pcb_dummy");
} else if (vista == "carcasa") {
    pieza_carcasa();
} else if (vista == "tapa") {
    // Tapa invertida: cara superior (o relieve) apoyada en Z = 0
    translate([0, 0, ext_alto + tapa_espesor + relieve_tecla])
        rotate([180, 0, 0])
            pieza_tapa_ensamble();
} else if (vista == "montura") {
    // Montura de costado (eje del manillar en Z) para imprimir sin soportes
    translate([0, 0, montura_ancho / 2])
        rotate([0, 90, 0])
            pieza_montura_ensamble();
} else if (vista == "cuerpo") {
    echo(CUERPOS = cuerpos(), PERMITIDAS = interferencias_permitidas());
    cuerpo(cuerpo);
}

