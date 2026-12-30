// =============================================================================
// rider-control — Carcasa para manillar (v0.2.0, EVT / OI-002)
// Cambios respecto a v0.1.0 (OI-001 real 2026-12-30):
//   - Interior PCB ampliado a 21.5 × 81.0 mm (entra cómoda con cinta doble faz)
//   - Tapa 100% plana en Z = 0 (cero soportes, terminación espejo) + holgura 0.10 mm
//   - 3 teclas pirámide trunca (3 mm alto) impresas aparte con pinchito cuadrado
//   - Ventana grande (16 × 20 mm) sobre ESP32-C3 para LED azul / acrílico opcional
//   - Marco perimetral de 2.2 mm en la cara USB-C (Y-)
//   - Cola de milano más abierta (~60°), holgura 0.45 mm y chaflán de entrada
// =============================================================================

// 1. Imports (include antes de use)
include <BOSL2/std.scad>
include <../../proceso/perfiles.scad>

// 2. Customizer
/* [Vista y Perfil] */
vista = "ensamble"; // [ensamble, carcasa, tapa, montura, tecla, cuerpo]
perfil_material = "PLA_04"; // [PLA_04, PETG_04, ASA_04]

/* [Botones en Tapa] */
lado_bisagra = "izquierda"; // [izquierda, derecha]
espesor_bisagra = 1.0; // [0.6:0.1:2.0]
ranura_tecla = 1.0; // [0.6:0.1:1.6]
tecla_alto = 3.0; // [1.5:0.5:5.0]

/* [Montura Manillar] */
d_manillar = 32.0; // [22.2:0.2:35.0]
pasacinto_ancho = 12.5; // [5.0:0.5:18.0]
pasacinto_alto = 3.0; // [1.5:0.5:5.0]

/* [Circuito Real] */
pcb_alto_total = 13.5; // [8.0:0.5:20.0]

// 3. Constantes y medidas reales (docs/CALIBRACION.md)
/* [Hidden] */
version_carcasa = "0.2.0";
cuerpo = ""; // Usado por scripts/interferencias.py con vista = "cuerpo"

$fn = 48;

nozzle = profile_nozzle(perfil_material);

// PCB perfboard real (20×80 mm) con holgura cómoda validada en OI-001
pcb_ancho     = 20.0; // eje X
pcb_largo     = 80.0; // eje Y (USB-C hacia Y-)
pcb_espesor   = 1.6;
cinta_espesor = 2.0;
int_ancho     = 21.5; // OI-001: 20.52 mm quedó muy justo
int_largo     = 81.0; // OI-001: 80.0 mm quedó muy justo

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
ext_ancho     = int_ancho + 2 * pared;
ext_largo     = int_largo + 2 * pared;
ext_alto      = piso + pcb_alto_total;
radio_ext     = 2.0;

// Marco perimetral USB-C en cara Y- (OI-001: 2.2 mm da rigidez sin tapar la ficha)
usbc_marco      = 2.2;
usbc_abertura_w = ext_ancho - 2 * usbc_marco;
usbc_abertura_h = pcb_alto_total - usbc_marco;

// Tapa a presión (100% plana en Z = 0, calce más firme que OI-001)
tapa_espesor   = 2.0;
labio_alto     = 2.4;
labio_espesor  = nozzle * 3;    // 1.2 mm
holgura_pres   = 0.10;          // OI-001: 0.20 mm quedó algo floja
holgura_tapa_z = 0.15;

// Geometría de teclas cantilever en tapa
tecla_largo_y  = 13.5;
tecla_ancho_x  = int_ancho - 4.0;
bisagra_largo  = 3.0;
embolo_d       = 5.0;

// Encastre tecla pirámide trunca (cubre toda la tecla sin tocar la bisagra)
pin_agujero    = 4.4;           // en la tapa
pin_lado       = 4.1;           // holgura 0.15 mm por lado para encastre firme
pin_alto       = 1.85;          // entra casi pasante en tapa_espesor = 2.0
tecla_base_x   = tecla_ancho_x - bisagra_largo - 0.5; // 14.0 mm
tecla_base_y   = tecla_largo_y - 0.5;                 // 13.0 mm
tecla_tope_x   = tecla_base_x - 3.8;                  // 10.2 mm (apoya en cama Z=0)
tecla_tope_y   = tecla_base_y - 3.8;                  // 9.2 mm
tecla_radio    = 1.0;

// Ventana grande en tapa sobre ESP32-C3 (LED azul / acrílico opcional)
vent_ancho = 16.0;
vent_largo = 20.0;
vent_y     = -pcb_largo / 2 + 15.0;
vent_radio = 2.0;

// Muesca de apertura para uña/destornillador
muesca_w = 8.0;
muesca_d = 2.0;
muesca_h = 1.6;

// Cola de milano mejorada (ángulo abierto ~60°, holgura generosa OI-002)
dovetail_ancho       = 12.0;
dovetail_alto        = 1.8;
dovetail_inclinacion = 1.04;    // 1.8 / tan(60°) ≈ 1.04 mm por lado (boca ~9.92 mm)
dovetail_holgura     = 0.45;    // OI-001: 0.25 mm se trabó
recorte_riel         = 0.35;    // juego vertical
dovetail_largo       = 36.0;
chaflan_entrada      = 0.6;

// Montura para manillar (tubo horizontal en X, alineado con botón más cercano al ESP32)
montura_largo        = dovetail_largo;
montura_ancho        = ext_ancho + 2.0;
espesor_cresta       = 6.4;
abrazadera_bajada    = 6.0;
y_centro_montura     = btn_ys[2];
dovetail_largo_canal = (y_centro_montura + montura_largo / 2) - (-ext_largo / 2);

// 4. Funciones y módulos puros
function cuerpos() = ["carcasa", "tapa", "montura", "tecla_a", "tecla_b", "tecla_c", "pcb_dummy"];

// Las teclas tienen encastre intencional a presión en el agujero cuadrado de la tapa
function interferencias_permitidas() = [];

// Canal hembra cola de milano en la base de la carcasa (abierto hacia Y-, tope en botón C)
module canal_cola_milano() {
    w_boca  = dovetail_ancho - 2 * dovetail_inclinacion + 2 * dovetail_holgura;
    w_techo = dovetail_ancho + 2 * dovetail_holgura;
    l_canal = dovetail_largo_canal + dovetail_holgura;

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
        cuboid([ext_ancho, ext_largo, ext_alto],
               rounding = radio_ext, edges = "Z", anchor = BOTTOM);

        // Cavidad interior para PCB (21.5 × 81.0 mm)
        translate([0, 0, piso])
            cuboid([int_ancho, int_largo, pcb_alto_total + $profile_eps],
                   anchor = BOTTOM);

        // Apertura USB-C (Y-) con marco perimetral de 2.2 mm (atraviesa toda la pared frontal)
        translate([0, -ext_largo / 2 + pared / 2, piso + usbc_marco])
            cuboid([usbc_abertura_w, pared + 4 * $profile_eps, usbc_abertura_h + $profile_eps],
                   anchor = BOTTOM);

        // Canal hembra cola de milano en la base
        canal_cola_milano();

        // Muesca de apertura en borde superior derecho
        translate([ext_ancho / 2 - muesca_d / 2 + $profile_eps,
                   pcb_largo / 2 - 4.0,
                   ext_alto - muesca_h])
            cuboid([muesca_d + $profile_eps, muesca_w, muesca_h + $profile_eps],
                   anchor = BOTTOM);
    }
}

// Tapa en coordenadas de ensamble (cara superior 100% plana)
module pieza_tapa_ensamble() {
    dir_b = (lado_bisagra == "izquierda") ? -1 : 1;
    z_base_tapa = ext_alto;

    difference() {
        union() {
            // Placa superior
            translate([0, 0, z_base_tapa])
                cuboid([ext_ancho, ext_largo, tapa_espesor],
                       rounding = radio_ext, edges = "Z", anchor = BOTTOM);

            // Labio perimetral a presión (holgura 0.10 mm)
            translate([0, 0, z_base_tapa - labio_alto + $profile_eps])
                difference() {
                    cuboid([int_ancho - 2 * holgura_pres,
                            int_largo - 2 * holgura_pres,
                            labio_alto + $profile_eps],
                           anchor = BOTTOM);
                    translate([0, 0, -$profile_eps])
                        cuboid([int_ancho - 2 * holgura_pres - 2 * labio_espesor,
                                int_largo - 2 * holgura_pres - 2 * labio_espesor,
                                labio_alto + 3 * $profile_eps],
                               anchor = BOTTOM);
                    // Liberar labio sobre apertura USB-C
                    translate([0, -int_largo / 2, -$profile_eps])
                        cuboid([usbc_abertura_w + 2 * $profile_eps,
                                2 * labio_espesor + 2 * $profile_eps,
                                labio_alto + 3 * $profile_eps],
                               anchor = BOTTOM);
                }

            // 3 émbolos bajo el centro de cada tecla
            embolo_h = holgura_tapa_z;
            for (yb = btn_ys) {
                translate([0, yb, z_base_tapa - embolo_h + $profile_eps])
                    cyl(h = embolo_h + $profile_eps, d = embolo_d, anchor = BOTTOM);
            }
        }

        // Ranuras en U alrededor de las 3 teclas cantilever
        for (yb = btn_ys) {
            x_min = -tecla_ancho_x / 2;
            x_max =  tecla_ancho_x / 2;
            x_libre = (dir_b < 0) ? x_max : x_min;

            translate([0, yb + tecla_largo_y / 2 + ranura_tecla / 2, z_base_tapa - $profile_eps])
                cuboid([tecla_ancho_x + ranura_tecla, ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);
            translate([0, yb - tecla_largo_y / 2 - ranura_tecla / 2, z_base_tapa - $profile_eps])
                cuboid([tecla_ancho_x + ranura_tecla, ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);
            translate([x_libre - dir_b * ranura_tecla / 2, yb, z_base_tapa - $profile_eps])
                cuboid([ranura_tecla, tecla_largo_y + 2 * ranura_tecla, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);

            // Rebaje inferior en la raíz (bisagra viva)
            if (espesor_bisagra < tapa_espesor) {
                x_bis = dir_b * (tecla_ancho_x / 2 - bisagra_largo / 2);
                translate([x_bis, yb, z_base_tapa - $profile_eps])
                    cuboid([bisagra_largo, tecla_largo_y + $profile_eps,
                            (tapa_espesor - espesor_bisagra) + $profile_eps],
                           anchor = BOTTOM);
            }

            // Agujero cuadrado centrado en la zona útil de la tecla (fuera de la bisagra)
            x_tecla = -dir_b * (bisagra_largo / 2);
            translate([x_tecla, yb, z_base_tapa - $profile_eps])
                cuboid([pin_agujero, pin_agujero, tapa_espesor + 2 * $profile_eps],
                       anchor = BOTTOM);
        }

        // Ventana grande para LED azul (o acrílico futuro)
        translate([0, vent_y, z_base_tapa - $profile_eps])
            cuboid([vent_ancho, vent_largo, tapa_espesor + 2 * $profile_eps],
                   rounding = vent_radio, edges = "Z", anchor = BOTTOM);
    }
}

// Tecla pirámide trunca en posición de ensamble (cubre zona libre sin tocar bisagra)
module pieza_tecla_ensamble(yb) {
    dir_b = (lado_bisagra == "izquierda") ? -1 : 1;
    x_tecla = -dir_b * (bisagra_largo / 2);
    z_base = ext_alto + tapa_espesor;
    translate([x_tecla, yb, z_base]) {
        prismoid(size1 = [tecla_base_x, tecla_base_y],
                 size2 = [tecla_tope_x, tecla_tope_y],
                 h = tecla_alto,
                 rounding = tecla_radio,
                 anchor = BOTTOM);
        translate([0, 0, -pin_alto + $profile_eps])
            cuboid([pin_lado, pin_lado, pin_alto + $profile_eps],
                   chamfer = 0.25, edges = BOTTOM, anchor = BOTTOM);
    }
}

// Tecla orientada para imprimir: cara más chica (tope) pegada a la cama Z = 0 (cero soportes!)
module pieza_tecla_impresion() {
    translate([0, 0, tecla_alto])
        rotate([180, 0, 0]) {
            prismoid(size1 = [tecla_base_x, tecla_base_y],
                     size2 = [tecla_tope_x, tecla_tope_y],
                     h = tecla_alto,
                     rounding = tecla_radio,
                     anchor = BOTTOM);
            translate([0, 0, -pin_alto + $profile_eps])
                cuboid([pin_lado, pin_lado, pin_alto + $profile_eps],
                       chamfer = 0.25, edges = BOTTOM, anchor = BOTTOM);
        }
}

// Montura para manillar Ø32 mm con riel cola de milano 60° y chaflán de entrada
module pieza_montura_ensamble() {
    r_man = d_manillar / 2;
    w_boca = dovetail_ancho - 2 * dovetail_inclinacion;
    z_tope_tubo = -espesor_cresta;
    z_centro_tubo = z_tope_tubo - r_man;

    translate([0, y_centro_montura, 0])
        difference() {
            union() {
                // Bloque silla del manillar (eje del tubo = X)
                translate([0, 0, z_tope_tubo - abrazadera_bajada])
                    cuboid([montura_ancho, montura_largo, espesor_cresta + abrazadera_bajada],
                           anchor = BOTTOM);

                // Riel macho cola de milano 60°
                translate([0, 0, -$profile_eps])
                    rotate([90, 0, 0])
                        linear_extrude(height = montura_largo - 2 * $profile_eps, center = true)
                            polygon([
                                [-w_boca / 2,         0],
                                [ w_boca / 2,         0],
                                [ dovetail_ancho / 2, dovetail_alto - recorte_riel + $profile_eps],
                                [-dovetail_ancho / 2, dovetail_alto - recorte_riel + $profile_eps]
                            ]);
            }

            // Chaflán de entrada en el extremo Y+ del riel para que embone fácil
            translate([0, montura_largo / 2 + $profile_eps, dovetail_alto - recorte_riel])
                rotate([45, 0, 0])
                    cuboid([dovetail_ancho + 2, chaflan_entrada * 2, chaflan_entrada * 2],
                           anchor = CENTER);

            // Arco cilíndrico del manillar (eje X)
            translate([0, 0, z_centro_tubo])
                rotate([0, 90, 0])
                    cyl(h = montura_ancho + 2 * $profile_eps, d = d_manillar, anchor = CENTER);

            // Pasacinto curvo concéntrico al manillar (abrazadera metálica sigue la curva del caño)
            r_in  = r_man + 1.4;
            r_out = r_in + pasacinto_alto;
            translate([0, 0, z_centro_tubo])
                rotate([0, 90, 0])
                    difference() {
                        cyl(h = pasacinto_ancho, r = r_out, anchor = CENTER);
                        cyl(h = pasacinto_ancho + 2 * $profile_eps, r = r_in, anchor = CENTER);
                    }
        }
}

// Dummy del circuito real para verificar colisiones
module dummy_pcb() {
    z_pcb = piso + cinta_espesor;
    color("#2E7D32")
    translate([0, 0, z_pcb])
        cuboid([pcb_ancho, pcb_largo, pcb_espesor], anchor = BOTTOM);

    for (yb = btn_ys) {
        color("#37474F")
        translate([0, yb, z_pcb + pcb_espesor - $profile_eps])
            cuboid([btn_cuerpo, btn_cuerpo, 3.5 + $profile_eps], anchor = BOTTOM);
        color("#212121")
        translate([0, yb, z_pcb + pcb_espesor + 3.5 - $profile_eps])
            cyl(h = max(0.5, btn_vastago_h) + $profile_eps, d = btn_vastago_d, anchor = BOTTOM);
    }

    color("#1565C0")
    translate([0, -pcb_largo / 2 + 12.5, z_pcb + pcb_espesor - $profile_eps])
        cuboid([18.0, 22.5, 4.5 + $profile_eps], anchor = BOTTOM);
}

// Despachador de cuerpos en posición de ensamble (SPOT)
module cuerpo(nombre) {
    if (nombre == "carcasa")        pieza_carcasa();
    else if (nombre == "tapa")      pieza_tapa_ensamble();
    else if (nombre == "montura")   pieza_montura_ensamble();
    else if (nombre == "tecla_a")   pieza_tecla_ensamble(btn_ys[0]);
    else if (nombre == "tecla_b")   pieza_tecla_ensamble(btn_ys[1]);
    else if (nombre == "tecla_c")   pieza_tecla_ensamble(btn_ys[2]);
    else if (nombre == "pcb_dummy") dummy_pcb();
}

// 5. Layout / Vistas
if (vista == "ensamble") {
    color("#455A64") cuerpo("carcasa");
    color("#ECEFF1", 0.92) cuerpo("tapa");
    color("#22C55E") cuerpo("tecla_a");
    color("#EF4444") cuerpo("tecla_b");
    color("#38BDF8") cuerpo("tecla_c");
    color("#37474F") cuerpo("montura");
    cuerpo("pcb_dummy");
} else if (vista == "carcasa") {
    pieza_carcasa();
} else if (vista == "tapa") {
    // Tapa 100% plana contra la cama (cero soportes, terminación espejo)
    translate([0, 0, ext_alto + tapa_espesor])
        rotate([180, 0, 0])
            pieza_tapa_ensamble();
} else if (vista == "montura") {
    translate([0, 0, montura_ancho / 2])
        rotate([0, 90, 0])
            pieza_montura_ensamble();
} else if (vista == "tecla") {
    pieza_tecla_impresion();
} else if (vista == "cuerpo") {
    echo(CUERPOS = cuerpos(), PERMITIDAS = interferencias_permitidas());
    cuerpo(cuerpo);
}
