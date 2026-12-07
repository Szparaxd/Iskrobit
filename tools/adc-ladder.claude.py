"""Analiza sieci rezystorowej (1 linia ADC, 5 styków w układzie prefiksowym).

Uruchom: python tools/adc-ladder.claude.py
Model: VCC - R0 - ADC; od ADC do GND równoległe gałęzie Si+Ri dla zwartych styków 1..n.
Odczyt ratiometryczny: code = 1023 * V/VCC. Worst-case: R0 i Ri skrajnie w tolerancji.
"""
from itertools import product

FULL = 1023


def ratio(r0, rs, n):
    g = sum(1 / r for r in rs[:n])
    return 1 / (1 + r0 * g)


def worst_case(r0, rs, tol):
    """Zwraca (min, max) kodu ADC dla każdego n przy tolerancji tol (np. 0.01)."""
    out = []
    for n in range(len(rs) + 1):
        codes = []
        for s0, *si in product((-1, 1), repeat=n + 1):
            r0x = r0 * (1 + s0 * tol)
            rsx = [r * (1 + s * tol) for r, s in zip(rs[:n], si)]
            codes.append(FULL * ratio(r0x, rsx, n))
        out.append((min(codes), max(codes)))
    return out


def report(name, r0, rs):
    print(f"\n== {name}: R0={r0/1e3:g}k, R1..R5={[r/1e3 for r in rs]} k ==")
    nominal = [FULL * ratio(r0, rs, n) for n in range(6)]
    print("nominal codes:", [round(c) for c in nominal])
    print("min step:", round(min(a - b for a, b in zip(nominal, nominal[1:]))))
    for tol in (0.01, 0.05):
        wc = worst_case(r0, rs, tol)
        # margines = odstęp między najgorszym min poziomu n a najgorszym max poziomu n+1
        gaps = [wc[n][0] - wc[n + 1][1] for n in range(5)]
        print(f"tol {tol:.0%}: worst-case gap between levels: {[round(g) for g in gaps]}")
    i_max = 3.0 / (r0 + 1 / sum(1 / r for r in rs))
    print(f"divider current n=5 @3.0V: {i_max*1e6:.0f} uA")
    return nominal


def solve_equal_spacing(r0, v_last):
    """Ri dające równe odstępy od 1.0 do v_last (idealne, przed zaokrągleniem do E24)."""
    targets = [1 - k * (1 - v_last) / 5 for k in range(6)]
    g_cum = [(1 / v - 1) / r0 for v in targets]
    return [1 / (b - a) for a, b in zip(g_cum, g_cum[1:])]


if __name__ == "__main__":
    readme = report("README (rowne 100k)", 22e3, [100e3] * 5)
    ideal = solve_equal_spacing(22e3, 0.2)
    print("\nideal Ri for equal spacing to 0.2*VCC [k]:", [round(r / 1e3, 1) for r in ideal])
    e24 = report("Claude E24", 22e3, [120e3, 82e3, 47e3, 27e3, 10e3])
    assert readme[0] == FULL and abs(readme[5] - FULL / 2.1) < 1e-9  # zgodnie z wzorem z README
    assert min(a - b for a, b in zip(e24, e24[1:])) > 2 * min(a - b for a, b in zip(readme, readme[1:]))
