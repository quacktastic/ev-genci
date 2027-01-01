#!/bin/sh
# Vita paketi: VitaSDK kuruluysa onunla, degilse Docker'daki vitasdk/vitasdk ile derler. Cikti: vita/evgenci.vpk
set -e
cd "$(dirname "$0")/.."
mkdir -p build/vita vita
if [ -n "$VITASDK" ]; then
  cmake -S . -B build/vita
  cmake --build build/vita
elif docker container inspect evgenci-vita >/dev/null 2>&1; then
  docker start -a evgenci-vita
else
  docker run --name evgenci-vita --network none --user "$(id -u):$(id -g)" -v "$PWD:/src:ro" -v "$PWD/build/vita:/out" -w /out vitasdk/vitasdk:minimal-non-root sh -c 'cmake -S /src -B /out && cmake --build /out -j4'
fi
cp build/vita/evgenci.vpk vita/evgenci.vpk
ls -la vita/evgenci.vpk
