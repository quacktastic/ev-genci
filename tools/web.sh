#!/bin/sh
# Tarayici surumu: docs/index.html (tek dosya, GitHub Pages "docs" klasorunden yayinlar). Derleyici: Zig 0.13 (ZIG=/yol/zig ya da: pip install ziglang==0.13.0)
set -e; cd "$(dirname "$0")/.."; mkdir -p build/web docs
if [ -z "$ZIG" ]; then if command -v zig >/dev/null; then ZIG=zig; else ZIG="python3 -m ziglang"; fi; fi
$ZIG cc -target wasm32-wasi -mexec-model=reactor -std=gnu99 -O2 -ffast-math -funsigned-char -Wall -Wno-misleading-indentation -Wno-missing-field-initializers -Wno-missing-braces -include web/dosya.h '-DSAVE_PATH="evgenci.sav"' -Wl,--strip-all -Wl,-z,stack-size=1048576 \
 src/main_web.c src/gfx.c src/audio.c src/common.c src/resto.c src/scooter.c src/kosu.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c src/game.c -o build/web/oyun.wasm
python3 -I - <<'P'
import base64
b=lambda f: base64.b64encode(open(f,'rb').read()).decode()
t=open('web/sayfa.html',encoding='utf-8').read().replace('@WASM@',b('build/web/oyun.wasm')).replace('@IKON@',b('sce_sys/icon0.png'))
open('docs/index.html','w',encoding='utf-8').write(t)
P
ls -l build/web/oyun.wasm docs/index.html
