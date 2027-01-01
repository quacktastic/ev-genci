CFLAGS=-std=gnu99 -O2 -Wall -Wextra -Wno-misleading-indentation -Wno-missing-field-initializers
OYUN=src/gfx.c src/audio.c src/common.c src/resto.c src/scooter.c src/kosu.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c src/game.c
pc: evgenci-pc
evgenci-pc: $(OYUN) src/main_pc.c src/core.h src/game.h
	$(CC) $(CFLAGS) $(OYUN) src/main_pc.c -o $@ -lX11 -lpthread -lm
oyna: pc
	./evgenci-pc
# make muzik DOSYA=/yol/sarki.mp3 [BAS=30] [SURE=90]
muzik:
	@test -f "$(DOSYA)" || { echo 'Kullanim: make muzik DOSYA=/yol/sarki.mp3 [BAS=saniye] [SURE=saniye]'; exit 1; }
	mkdir -p muzik && ffmpeg -v error -y -ss $(or $(BAS),0) $(if $(SURE),-t $(SURE)) -i "$(DOSYA)" -vn -map_metadata -1 -af loudnorm=I=-17:TP=-2 -ac 1 -ar 48000 -c:a pcm_s16le muzik/menu.wav
	@ls -lh muzik/menu.wav
test:
	mkdir -p build/test && $(CC) -std=gnu99 -O2 -g -w -fsanitize=address,undefined tools/test.c src/gfx.c src/audio.c src/yayin.c src/oda.c src/onegle.c src/klik.c src/magaza.c src/duzen.c -lm -o build/test/t && $(CC) -std=gnu99 -O2 -g -w -fsanitize=address,undefined '-DSAVE_PATH="/dev/null"' tools/yayin_bot.c src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o build/test/yb && $(CC) -std=gnu99 -O2 -g -w -fsanitize=address,undefined '-DSAVE_PATH="/dev/null"' tools/oda_bot.c src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o build/test/ob && $(CC) -std=gnu99 -O2 -g -w -fsanitize=address,undefined '-DSAVE_PATH="/dev/null"' tools/onegle_bot.c src/common.c src/klik.c src/magaza.c src/gfx.c src/audio.c -lm -o build/test/omb && build/test/t build/test && build/test/yb build/test && build/test/ob build/test && build/test/omb build/test
# fragman videolari (klipler build/fragman icinde kalir; ffmpeg gerekir)
fragman:
	tools/fragman/hazirla.sh build/fragman && tools/fragman/video.sh build/fragman fragman/evgenci_fragman.mp4 && tools/fragman/dikey.sh build/fragman fragman/evgenci_dikey.mp4
# Vita paketi: vita/evgenci.vpk
vita:
	tools/vita.sh
.PHONY: pc oyna muzik test fragman vita web
# Tarayici surumu: docs/index.html
web:
	tools/web.sh
