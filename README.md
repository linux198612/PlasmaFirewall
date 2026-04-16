# PlasmaFirewall

Qt6/C++ alapú saját tűzfal-projekt két alkalmazással:

- `plasmafirewalld` (daemon)
- `plasmafirewall-gui` (desktop GUI)

## Mit tud most?

- Daemon + GUI IPC kapcsolaton keresztül (`QLocalSocket`)
- Szebb, több elemes GUI (fülek, státusz, lista, port beállítás)
- Többnyelvű felület (magyar + angol)
- Weboldal-domain tiltólista kezelése
- Böngészőben blokkolási oldal visszaadása a beépített webszűrő proxyból (HTTP demo mód)
- systemd integráció
- CPack csomagolás: `.deb` + `.zip`

## Fontos működési megjegyzés

A webszűrés a daemon saját HTTP proxy modulján keresztül működik (nem iptables). Ahhoz, hogy a böngészőben megjelenjen a blokkolási oldal, a böngésző HTTP proxyját a daemon proxy portjára kell állítani (alapértelmezett: `127.0.0.1:8080`).

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Telepítés

```bash
sudo cmake --install build
sudo systemctl daemon-reload
sudo systemctl enable --now plasmafirewalld.service
```

## Csomagolás (DEB + ZIP)

```bash
cd build
cpack
```

## Következő fejlesztések (ajánlott)

- HTTPS kezelés fejlesztése (jelenleg HTTP demo fókusz)
- Alacsony szintű, saját csomagszűrő motor (eBPF/netfilter userspace együttműködés)
- Szabály export/import, profilok, audit log és jogosultságkezelés
