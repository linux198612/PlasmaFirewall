# PlasmaFirewall

Qt6/C++ alapú tűzfal projektvázlat két alkalmazással:

- `plasmafirewalld`: háttérben futó daemon (QLocalServer IPC-vel)
- `plasmafirewall-gui`: Qt6 Widgets GUI kliens

## Követelmények

- CMake 3.21+
- Qt6 (Core, Widgets, Network)
- Linux + systemd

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

A kimenetben `.deb` és `.zip` artifact is készül.

## Fontos megjegyzés

Ez jelenleg egy **fejlesztői alap**: az IPC, GUI és systemd integráció kész, de a valós tűzfalszabály-alkalmazást (nftables/iptables, jogosultságkezelés, rule-validáció, audit log) még erősíteni kell production használathoz.
