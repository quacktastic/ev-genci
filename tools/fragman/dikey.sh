#!/bin/sh
# Dikey kisa fragman (1080x1920, 60 kare): dikey.sh KLASOR CIKTI   (once hazirla.sh klipleri uretmis olmali)
set -e
cd "$(dirname "$0")/../.."
O=$1
gcc -std=gnu99 -O2 -w '-DSAVE_PATH="/dev/null"' -Isrc tools/fragman/dikey.c src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o "$O/dikey"
rm -f "$O/dikey.wav"
"$O/dikey" "$O/klip" "$O/dikey.wav" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb0 -s 360x640 -r 60 -i - -c:v libx264rgb -qp 0 -preset ultrafast "$O/dikey.mkv"
[ -s "$O/dikey.wav" ] || { echo "kurgu yarida kaldi"; exit 1; }
ffmpeg -v error -y -i "$O/dikey.mkv" -i "$O/dikey.wav" -vf "scale=1080:1920:flags=neighbor,scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -af "loudnorm=I=-14:TP=-1.5:LRA=9,aresample=48000" -c:v libx264 -preset veryfast -crf 17 -tune animation -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -ac 2 -movflags +faststart "$2"
