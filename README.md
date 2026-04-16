# PlasmaFirewall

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


