// Iskrobit — stanowisko jednej kartki: T-IR (odbicie), O5 (bariera w rynnie), M4 (krańcówka kontrolna).
// Autor: Claude Code, Faza 3. Interfejs elektroniki: docs/one-page-bench.codex.md (Codex).
// Opis, montaż i ograniczenia: docs/one-page-bench-cad.claude.md
//
// WYMIARY TO PARAMETRY DO PRZYMIARKI, NIE SPRAWDZONE WYMIARY. Przed drukiem zmierzyć suwmiarką:
// grubość kartki z okleiną, diody 3 mm (kołnierz, długość), TCRT5000, mikroprzełącznik.
// Model nie był renderowany przez autora (brak OpenSCAD na stanowisku) — asercje poniżej
// sprawdzają geometrię przy każdym renderze. Wymaga OpenSCAD >= 2019.05.
//
// Eksport jednej części:
//   openscad -D 'part="cassette_o5"' -o cassette_o5.stl one-page-bench.claude.scad
//
// Układ: deska bazowa z = 0, grzbiet kartki x = 0, wolna krawędź x = page_w,
// język wystaje w +X na środku tongue_y. Kasety mają "datum" = powierzchnię podparcia języka.

/* [Część] */
part = "assembly"; // [assembly, spine_rail, base_rail, edge_rail, spacer_rail, edge_spacer_rail, holder, cassette_tir, cassette_o5, m4_plate, shutter_ref, page_outline]
assembly_cassette = "o5"; // [o5, tir]

/* [Kartka] */
page_w = 150;     // X: od grzbietu do wolnej krawędzi
page_h = 150;     // Y
page_t = 2.0;     // zmierzyć razem z okleiną
tongue_w = 12;    // Y, wzdłuż krawędzi
tongue_l = 10;    // X, wysunięcie poza krawędź
tongue_y = 75;    // środek języka

/* [Stos] */
lift = 20;        // spód kartki nad deską przy dystansie 0 mm
spacer_t = 4;     // jedna listwa dystansowa (dystanse 0/4/8 mm)
spacer_n = 0;     // [0:1:2] tylko podgląd złożenia
rail_w = 14;
pin_d = 1.95;     // otwór na kołek z odcinka filamentu 1,75 mm
pin_depth = 4;

/* [Pasowania i śruby] */
clr = 0.25;       // luz na stronę
m3_slot_w = 3.4;
m3_head_d = 5.6;
m3_tap_d = 2.8;   // otwór pod wkręcenie M3 w PLA
m2_d = 2.3;
wood_screw_d = 4.2;

/* [Optyka 3 mm] */
led_d = 3.15;
led_flange_d = 4.1;
led_len = 4.5;    // od kołnierza do czubka soczewki — zmierzyć

/* [T-IR] */
tir_sensor = "led3"; // [led3, tcrt5000]
tir_pitch = 5.0;     // rozstaw osi emiter–detektor (led3)
tir_tilt = 0;        // [0:1:20] pochylenie osi ku sobie, stopnie
tir_window_depth = 1.5; // czoło czujnika pod powierzchnią podparcia języka
tcrt_pocket = [10.4, 6.0]; // TCRT5000 10,2 x 5,8 mm + luz — zmierzyć
tir_lip = 0.6;       // kołnierz zatrzymujący TCRT5000 od góry
tir_body_h = 10;

/* [O5] */
o5_gap = 14;         // [12, 14, 16] prześwit między ściankami (język 12 mm)
o5_wall = 7;
o5_membrane = 1.2;   // ścianka ze szczeliną przed soczewką
o5_slit_h = 1.0;     // wysokość szczeliny (Z) — musi być < grubość kartki
o5_slit_w = 2.0;     // szerokość szczeliny (X)
o5_beam_dz = 0;      // celowe przesunięcie osi wiązki od środka warstwy języka
o5_floor_t = 5;
o5_wall_above = 6;   // ścianka ponad warstwą języka (osłona przed światłem z boku)

/* [Uchwyt] */
post_t = 6;
post_w = 28;
base_l = 40;
base_t = 4;
screw_dy = 7;        // dwie śruby zacisku: y = ±screw_dy
bp_t = 4;            // grubość płytki tylnej kasety
screw_below = 3;     // śruby zacisku kasety optycznej pod datum
datum_offset = 0;    // podgląd: datum kasety względem spodu kartki

/* [M4] */
m4_y = 115;
m4_body = [20, 6.4, 10.2]; // dł. (X) x gr. (Y) x wys. (Z) — zmierzyć
m4_hole_pitch = 9.5;
m4_hole_z = 3;       // wysokość otworów nad spodem korpusu — zmierzyć
m4_lever_h = 3;      // wysokość dźwigni nad korpusem w stanie puszczonym — zmierzyć
m4_press = 1;        // ugięcie dźwigni przez leżącą kartkę
m4_reach = 30;
m4_screw_above = 6;
m4_cutout = 30;      // wycięcie w listwie przy krawędzi pod dźwignię M4

$fn = 40;
eps = 0.01;

// ---------- wartości pochodne ----------
function z_page(n) = lift + n * spacer_t;
function m4_datum(n) = z_page(n) - m4_body[2] - m4_lever_h + m4_press;
function cas_screw_z(n) = z_page(n) - screw_below;

tongue_xc = page_w + tongue_l / 2;
cas_x0 = page_w + 2 * clr;               // kaseta zaczyna się za krawędzią kartki
cas_x1 = page_w + tongue_l + 5;          // 5 mm za czubkiem języka
cas_len = cas_x1 - cas_x0;
post_x = cas_x1 + bp_t;                  // przednia ściana słupka
o5_outer = o5_gap + 2 * o5_wall;

slot_z0 = min(cas_screw_z(0) - 4, m4_datum(0) + m4_screw_above - 2);
slot_z1 = max(cas_screw_z(2) + 2, m4_datum(2) + m4_screw_above + 2);
post_h = slot_z1 + 5;
edge_rail_x = page_w - rail_w - 1;

// ---------- asercje geometrii ----------
assert(o5_gap >= tongue_w, "O5: prześwit rynny mniejszy niż szerokość języka");
if (o5_gap - tongue_w < 1) echo("UWAGA O5: luz boczny języka < 0,5 mm na stronę — 12 mm to próba graniczna (za 0007.codex.md); do pierwszej próby 14 mm");
assert(o5_slit_h <= page_t - 0.4, "O5: szczelina musi być co najmniej 0,4 mm niższa niż grubość kartki");
assert(abs(o5_beam_dz) + o5_slit_h / 2 <= page_t / 2, "O5: szczelina wychodzi poza warstwę języka");
assert(o5_wall >= o5_membrane + led_len + 1, "O5: ścianka za cienka na diodę 3 mm");
assert(cas_x0 > page_w, "Kaseta wchodzi pod kartkę");
assert(page_w + tongue_l + 2 <= cas_x1, "Za mały luz przed czubkiem języka");
assert(tir_pitch >= led_flange_d + 0.8, "T-IR: za mały rozstaw diod (przegroda < 0,8 mm)");
assert(tir_body_h >= tir_window_depth + led_len + 2, "T-IR: korpus za niski");
assert(tir_sensor != "tcrt5000" || tcrt_pocket[0] <= 24 - 2, "T-IR: TCRT5000 nie mieści się w korpusie");
assert(slot_z0 - m3_head_d / 2 >= base_t + 0.5, "Łeb śruby zacisku koliduje z podstawą uchwytu");
assert(z_page(0) - 4 - 8 >= 0, "Płytka tylna kasety T-IR przy najniższym datum sięga deski");
assert(z_page(0) - 4 - tir_body_h >= 0, "Kaseta T-IR przy najniższym datum sięga deski");
assert(m4_datum(0) - 3 >= 0, "Uchwyt M4 sięga deski — zwiększ lift");
assert(m4_datum(2) + m4_body[2] - 2 < z_page(2), "Ścianka M4 sięga kartki");
assert(abs(m4_y - tongue_y) >= m4_cutout / 2 + tongue_w / 2 + 5, "M4 za blisko języka (pole optyczne)");
assert(abs(m4_y - tongue_y) >= post_w + 2, "Uchwyty T-IR/O5 i M4 kolidują");
assert(m4_cutout / 2 >= m4_body[1] / 2 + clr + 3 + 1, "Wycięcie listwy za wąskie na uchwyt M4");
assert(m4_y - m4_cutout / 2 > 10 + pin_d && m4_y + m4_cutout / 2 < page_h - 10 - pin_d, "Wycięcie M4 przecina kołki");
assert(cas_screw_z(spacer_n) + datum_offset >= slot_z0 && cas_screw_z(spacer_n) + datum_offset <= slot_z1, "datum_offset poza zakresem szczelin słupka");

echo(str("z kartki [mm] dla 0/4/8: ", z_page(0), " / ", z_page(1), " / ", z_page(2)));
echo(str("szczeliny słupka z = ", slot_z0, "..", slot_z1, ", wysokość słupka ", post_h));
echo(str("O5: tolerancja pionowa wiązki ±", (page_t - o5_slit_h) / 2 - abs(o5_beam_dz), " mm; luz boczny języka ±", (o5_gap - tongue_w) / 2, " mm"));

// ---------- pomocnicze ----------
module slot_x(z0, z1, w, len) // szczelina pionowa przez ściankę prostopadłą do X
    hull() for (z = [z0, z1]) translate([0, 0, z]) rotate([0, 90, 0]) cylinder(d = w, h = len);

module slot_z(x0, x1, w, h) // szczelina wzdłuż X przez płytę poziomą
    hull() for (x = [x0, x1]) translate([x, 0, -eps]) cylinder(d = w, h = h + 2 * eps);

// Płytka tylna kasety (tył przy x = 0, kaseta rośnie w -X), wysokość z0..z1 względem datum.
module back_plate(z0, z1, w = post_w)
    translate([-bp_t, -w / 2, z0]) cube([bp_t, w, z1 - z0]);

module clamp_holes(z, depth = bp_t + 5)
    for (s = [-1, 1]) translate([-depth, s * screw_dy, z]) rotate([0, 90, 0]) cylinder(d = m3_tap_d, h = depth + eps);

// ---------- części: kartka i listwy ----------
module page_outline() // 2D, do wydruku jako szablon cięcia
    offset(r = 1.5) offset(delta = -1.5) union() {
        square([page_w, page_h]);
        translate([page_w - 2, tongue_y - tongue_w / 2]) square([tongue_l + 2, tongue_w]);
    }

module rail(h, cut = false, through = false) {
    difference() {
        cube([rail_w, page_h, h]);
        for (y = [10, page_h - 10])
            translate([rail_w / 2, y, through ? -eps : h - pin_depth]) cylinder(d = pin_d, h = (through ? h : pin_depth) + 2 * eps);
        if (cut) translate([-eps, m4_y - m4_cutout / 2, -eps]) cube([rail_w + 2 * eps, m4_cutout, h + 2 * eps]);
    }
}

// ---------- uchwyt (wspólny dla kasety optycznej i M4) ----------
// Lokalnie: przednia ściana słupka x = 0, środek y = 0, deska z = 0.
module holder() {
    difference() {
        union() {
            translate([0, -post_w / 2, 0]) cube([post_t, post_w, post_h]);
            translate([0, -post_w / 2, 0]) cube([post_t + base_l, post_w, base_t]);
        }
        for (s = [-1, 1]) translate([-eps, s * screw_dy, 0]) slot_x(slot_z0, slot_z1, m3_slot_w, post_t + 2 * eps);
        for (s = [-1, 1]) translate([0, s * (post_w / 2 - 5), 0]) slot_z(post_t + 7, post_t + base_l - 6, wood_screw_d, base_t);
    }
}

// ---------- kasety ----------
// Lokalnie: tył płytki tylnej x = 0 (dociśnięty do słupka), datum z = 0, środek y = 0.
bx = tongue_xc - post_x; // oś języka w układzie kasety

module led_bore_up() { // dioda wkładana od spodu, czubek soczewki tir_window_depth pod datum
    translate([0, 0, -tir_window_depth - eps]) cylinder(d = led_d, h = tir_window_depth + 1);
    translate([0, 0, -tir_window_depth - led_len]) cylinder(d = led_d, h = led_len + eps);
    translate([0, 0, -tir_body_h - 5]) cylinder(d = led_flange_d, h = tir_body_h + 5 - tir_window_depth - led_len);
}

module cassette_tir() {
    bw = 24;
    difference() {
        union() {
            translate([-bp_t - cas_len, -bw / 2, -tir_body_h]) cube([cas_len, bw, tir_body_h]);
            back_plate(-8, 0);
        }
        clamp_holes(-screw_below);
        translate([bx, 0, 0])
            if (tir_sensor == "tcrt5000") {
                // gniazdo od spodu (dłuższy bok wzdłuż Y), kołnierz tir_lip zatrzymuje czoło
                translate([-tcrt_pocket[1] / 2, -tcrt_pocket[0] / 2, -tir_body_h - eps])
                    cube([tcrt_pocket[1], tcrt_pocket[0], tir_body_h - tir_window_depth + eps]);
                translate([-tcrt_pocket[1] / 2 + tir_lip, -tcrt_pocket[0] / 2 + tir_lip, -tir_window_depth - eps])
                    cube([tcrt_pocket[1] - 2 * tir_lip, tcrt_pocket[0] - 2 * tir_lip, tir_window_depth + 1]);
            } else {
                // dwa osobne otwory: ścianka między nimi to przegroda optyczna
                for (s = [-1, 1]) translate([0, s * tir_pitch / 2, 0]) rotate([s * tir_tilt, 0, 0]) led_bore_up();
            }
    }
}

module led_bore_side() { // lokalnie +Z = na zewnątrz ścianki; szczelina w membranie przy wewnętrznej ściance
    translate([-o5_slit_w / 2, -o5_slit_h / 2, -eps]) cube([o5_slit_w, o5_slit_h, o5_membrane + 2 * eps]);
    translate([0, 0, o5_membrane]) cylinder(d = led_d, h = led_len + eps);
    translate([0, 0, o5_membrane + led_len]) cylinder(d = led_flange_d, h = o5_wall + 5);
}

module cassette_o5() {
    wh = page_t + o5_wall_above;
    beam_z = page_t / 2 + o5_beam_dz;
    difference() {
        union() {
            translate([-bp_t - cas_len, -o5_outer / 2, -o5_floor_t]) cube([cas_len, o5_outer, o5_floor_t]);
            for (y0 = [o5_gap / 2, -o5_outer / 2]) translate([-bp_t - cas_len, y0, 0]) cube([cas_len, o5_wall, wh]);
            back_plate(-o5_floor_t, wh, max(post_w, o5_outer));
        }
        clamp_holes(-screw_below);
        // emiter po +Y, detektor po -Y (lub odwrotnie — symetryczne); oś wiązki wzdłuż Y przez środek języka
        for (s = [-1, 1]) translate([bx, s * o5_gap / 2, beam_z]) rotate([s > 0 ? -90 : 90, 0, 0]) led_bore_side();
    }
}

module m4_plate() { // datum = spód korpusu krańcówki; krańcówka w y = 0, ścianka po +Y
    sx0 = -bp_t - m4_reach;
    wall_y = m4_body[1] / 2 + clr;
    difference() {
        union() {
            back_plate(-3, m4_screw_above + 6);
            translate([sx0, wall_y, -3]) cube([m4_reach, 3, 3 + m4_body[2] - 2]);
            translate([sx0, -m4_body[1] / 2, -3]) cube([m4_reach, m4_body[1] + clr + 3, 3]);
        }
        clamp_holes(m4_screw_above, bp_t);
        for (d = [-1, 1]) translate([sx0 + m4_reach / 2 + d * m4_hole_pitch / 2, 0, m4_hole_z])
            rotate([-90, 0, 0]) cylinder(d = m2_d, h = 20, center = true);
    }
}

module shutter_ref() // nieprzezroczysta przesłona odniesienia O5: owinąć taśmą aluminiową
    union() {
        cube([tongue_l + 15, tongue_w, page_t]);
        translate([tongue_l + 5, -4, 0]) cube([10, tongue_w + 8, page_t + 4]);
    }

// ---------- złożenie (podgląd) ----------
module assembly() {
    color("tan") {
        translate([-rail_w, 0, 0]) rail(lift);
        translate([page_w / 2 - rail_w / 2, 0, 0]) rail(lift);
        translate([edge_rail_x, 0, 0]) rail(lift, true);
    }
    if (spacer_n > 0) for (i = [0 : spacer_n - 1]) color("wheat") {
        translate([-rail_w, 0, lift + i * spacer_t]) rail(spacer_t, false, true);
        translate([page_w / 2 - rail_w / 2, 0, lift + i * spacer_t]) rail(spacer_t, false, true);
        translate([edge_rail_x, 0, lift + i * spacer_t]) rail(spacer_t, true, true);
    }
    color("SaddleBrown", 0.6) translate([0, 0, z_page(spacer_n)]) linear_extrude(page_t) page_outline();

    translate([post_x, tongue_y, 0]) color("gray") holder();
    translate([post_x, tongue_y, z_page(spacer_n) + datum_offset]) color("DimGray")
        if (assembly_cassette == "o5") cassette_o5(); else cassette_tir();

    translate([post_x, m4_y, 0]) color("gray") holder();
    translate([post_x, m4_y, m4_datum(spacer_n)]) {
        color("DimGray") m4_plate();
        color("red", 0.5) translate([-bp_t - m4_reach / 2 - m4_body[0] / 2, -m4_body[1] / 2, 0]) cube(m4_body);
    }
}

// ---------- wybór części ----------
if (part == "assembly") assembly();
else if (part == "spine_rail" || part == "base_rail") rail(lift);
else if (part == "edge_rail") rail(lift, true);
else if (part == "spacer_rail") rail(spacer_t, false, true);
else if (part == "edge_spacer_rail") rail(spacer_t, true, true);
else if (part == "holder") holder();
else if (part == "cassette_tir") rotate([0, 90, 0]) cassette_tir();   // drukować na płytce tylnej
else if (part == "cassette_o5") rotate([0, 90, 0]) cassette_o5();     // drukować na płytce tylnej
else if (part == "m4_plate") rotate([0, 90, 0]) m4_plate();
else if (part == "shutter_ref") shutter_ref();
else if (part == "page_outline") page_outline();
