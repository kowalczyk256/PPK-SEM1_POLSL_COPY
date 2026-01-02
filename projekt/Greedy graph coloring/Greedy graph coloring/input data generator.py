# Autor: Paweł Kowalczyk
# Rok: 2026
# Copyright (c) 2026. Wszelkie prawa zastrzeżone.

import random

ile_krawedzi = 1000
max_wierzcholek = 500
nazwa_pliku = "in.txt"

istniejace_krawedzie = set()

with open(nazwa_pliku, "w") as f:
    while len(istniejace_krawedzie) < ile_krawedzi:
        u = random.randint(1, max_wierzcholek)
        v = random.randint(1, max_wierzcholek)

        if u == v:
            continue

        krawedz = tuple(sorted((u, v)))

        if krawedz not in istniejace_krawedzie:
            istniejace_krawedzie.add(krawedz)
            f.write(f"({u}, {v}),\n")

print(f"Gotowe. Zapisano {len(istniejace_krawedzie)} krawedzi do pliku {nazwa_pliku}")