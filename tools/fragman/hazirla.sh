#!/bin/sh
# Bot dosyalarindan klip kaydedicileri uretir ve calistirir: hazirla.sh KLASOR
set -e; cd "$(dirname "$0")/../.."; O=$1; mkdir -p "$O/klip"
C="gcc -std=gnu99 -O2 -w -DSAVE_PATH=\"/dev/null\" -I. -Isrc -Itools/fragman"
for m in yayin oda onegle; do case $m in yayin) k=0;n=40;; *) k=0;n=60;; esac
 sed -e "s#\"../src/#\"src/#; s#^static const char\*od;#\#include \"kayit.h\"\n\#include \"tetik_$m.h\"\nstatic const char*od;#; s#od=c>1?v\[1\]:\".\";#od=c>1?v[1]:\".\";kdir_=od;#; s#int k=0;k<4;k++#int k=KBOT;k<4;k++#; s#${m}_start(); int#${m}_start();kbas(); int#; s#int z=${m}_update();#int z=${m}_update();kare(${m}_draw);TETIK KSON(60*60*45)#; s#if(k==1#if(0#" tools/${m}_bot.c > "$O/k_$m.c"
 grep -q "TETIK" "$O/k_$m.c"; grep -q "kbas" "$O/k_$m.c"
 $C "$O/k_$m.c" src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o "$O/k_$m" & done
sed -n '1,/^int main/p' tools/test.c | sed '$d; s#"../src/#"src/#' > "$O/k_kac.c"; cat tools/fragman/kac.inc >> "$O/k_kac.c"
$C "$O/k_kac.c" src/gfx.c src/audio.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c -lm -o "$O/k_kac" &
$C tools/fragman/ui.c src/gfx.c src/audio.c src/common.c src/resto.c src/scooter.c src/kosu.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c -lm -o "$O/k_ui" & wait
for m in yayin oda onegle; do "$O/k_$m" "$O/klip" > "$O/k_$m.txt" & done; "$O/k_ui" "$O/klip" > "$O/k_ui.txt" & for i in 0 1 2 3; do "$O/k_kac" "$O/klip" $i > "$O/k_kac$i.txt" & done; wait
cat "$O"/k_*.txt
