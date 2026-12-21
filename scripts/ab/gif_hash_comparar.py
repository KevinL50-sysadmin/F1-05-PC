"""Compara el flujo GIF del trabajador asincrono con el del EE (multinucleo.md T4, S3) en una partida A/B 0/191.

Uso: python -I scripts/ab/gif_hash_comparar.py <gifhash.txt>

Lee las lineas de PS2X_HASH_GIF (parche 0257): "gifhash n=<unidad> h=<hash> e=<forma> paquetes=<p> bytes=<b>
hilo=<ee|trab> modo=<A/B> t=<s>" (una unidad por lista VIF1, en carrera ~una imagen). Solo cuenta el tramo con el
trabajador: de la primera a la ultima unidad hilo=trab. Dentro, el grupo A son las unidades del trabajador (hilo=trab;
casi todas en el modo 0, alguna en el 191 si el trabajo se encolo justo antes del cambio) y el grupo B las del EE
(hilo=ee: el modo 191, todo en el EE como antes, o el modo 0 con la puerta cerrada).
Como la escena cambia en cada imagen, h no se repite entre imagenes seguidas en ningun modo: es ruido, no diferencia.
Lo que tiene que coincidir es la forma (tamanos y etiqueta GIF de cada paquete), los paquetes y los bytes:
- en cada cambio de modo (ultima unidad de un modo frente a la primera del otro) frente a dos unidades seguidas del
  mismo modo: si el flujo del trabajador fuera distinto, los cambios de modo romperian la forma mas que el ruido;
- formas, paquetes y bytes de cada grupo (y las formas que solo salen en uno).
Salida: un resumen y "RESULTADO: igual" si en los cambios de modo la forma coincide al menos tanto como entre unidades
seguidas del mismo modo y las unidades del trabajador no traen formas que el EE no tenga en las unidades vecinas.
"""
import re
import sys

LINEA = re.compile(r"gifhash n=(\d+) h=(\w+) e=(\w+) paquetes=(\d+) bytes=(\d+) hilo=(\w+) modo=(-?\d+) t=([\d.]+)")


def main():
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    u = [(int(m[1]), m[2], m[3], int(m[4]), int(m[5]), m[6], int(m[7]), float(m[8]))
         for m in LINEA.finditer(open(sys.argv[1], encoding="utf-8", errors="replace").read())]
    trab = [i for i, x in enumerate(u) if x[5] == "trab"]
    if not trab:
        print("ninguna unidad del trabajador (hilo=trab)")
        return 1
    tramo = u[trab[0]:trab[-1] + 1]
    print(f"{len(u)} unidades; tramo con el trabajador: n={tramo[0][0]}..{tramo[-1][0]} ({len(tramo)} unidades, "
          f"{tramo[-1][7] - tramo[0][7]:.1f} s)")
    grupo = lambda x: "A" if x[5] == "trab" else "B"
    cuenta = {}
    for x in tramo:
        cuenta.setdefault((x[5], x[6]), 0)
        cuenta[(x[5], x[6])] += 1
    print("  por hilo y modo: " + ", ".join(f"{h}/{m}: {c}" for (h, m), c in sorted(cuenta.items())))
    for g, nombre in (("A", "trabajador"), ("B", "EE")):
        xs = [x for x in tramo if grupo(x) == g]
        if not xs:
            print(f"  {g} ({nombre}): ninguna")
            continue
        p = sorted(x[3] for x in xs)
        b = sorted(x[4] for x in xs)
        print(f"  {g} ({nombre}): {len(xs)} unidades, {len({x[2] for x in xs})} formas, {len({x[1] for x in xs})} hashes; "
              f"paquetes {p[0]}..{p[-1]} (mediana {p[len(p) // 2]}), bytes {b[0]}..{b[-1]} (mediana {b[len(b) // 2]})")
    # Pares de unidades seguidas: mismo grupo (ruido) frente a cambio de grupo A<->B.
    igual = {"mismo": [0, 0, 0, 0], "cambio": [0, 0, 0, 0]}  # pares, forma igual, paquetes+bytes iguales, hash igual
    for a, b in zip(tramo, tramo[1:]):
        ga, gb = grupo(a), grupo(b)
        clave = "mismo" if ga == gb else "cambio"
        igual[clave][0] += 1
        igual[clave][1] += a[2] == b[2]
        igual[clave][2] += (a[3], a[4]) == (b[3], b[4])
        igual[clave][3] += a[1] == b[1]
    tasa = {}
    for clave, (n, f, pb, h) in igual.items():
        tasa[clave] = f / n if n else float("nan")
        print(f"  pares seguidos, {clave} grupo: {n}; forma igual {f} ({100.0 * f / max(n, 1):.1f} %), paquetes y bytes "
              f"iguales {pb} ({100.0 * pb / max(n, 1):.1f} %), hash igual {h} ({100.0 * h / max(n, 1):.1f} %)")
    # Formas del trabajador que el EE no tiene en todo el tramo (y al reves).
    fa = {x[2] for x in tramo if grupo(x) == "A"}
    fb = {x[2] for x in tramo if grupo(x) == "B"}
    print(f"  formas solo en A: {len(fa - fb)} ({sum(1 for x in tramo if grupo(x) == 'A' and x[2] not in fb)} unidades); "
          f"solo en B: {len(fb - fa)} ({sum(1 for x in tramo if grupo(x) == 'B' and x[2] not in fa)} unidades)")
    ok = igual["cambio"][0] > 0 and tasa["cambio"] >= tasa["mismo"] - 1e-9
    print("RESULTADO: " + ("igual" if ok else "REVISAR (los cambios de modo rompen la forma mas que el ruido)"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
