#!/bin/sh
# Klipleri kurgular ve 1080p60 mp4 yapar: video.sh KLASOR CIKTI
set -e; cd "$(dirname "$0")/../.."; O=$1; mkdir -p "$(dirname "$2")"
gcc -std=gnu99 -O2 -w '-DSAVE_PATH="/dev/null"' -Isrc tools/fragman/kurgu.c src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o "$O/kurgu"
rm -f "$O/ses.wav"
"$O/kurgu" "$O/klip" "$O/ses.wav" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb0 -s 480x272 -r 60 -i - -c:v libx264rgb -qp 0 -preset ultrafast "$O/ham.mkv"
[ -s "$O/ses.wav" ] || { echo "kurgu yarida kaldi"; exit 1; }
ffmpeg -v error -y -i "$O/ham.mkv" -i "$O/ses.wav" -vf "scale=1920:1088:flags=neighbor,crop=1920:1080,scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -af "loudnorm=I=-14:TP=-1.5:LRA=9,aresample=48000" -c:v libx264 -preset veryfast -crf 16 -tune animation -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -ac 2 -movflags +faststart "$2"
