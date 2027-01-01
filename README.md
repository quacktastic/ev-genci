# Ev Genci

A comedy arcade game in Turkish about a smug stay-at-home streamer.
Written in C with one shared codebase for browser, PS Vita and Linux.
24 restaurant levels, several game modes and a character creator.
Built with Claude Code. Play it in your browser via the link below.

**[▶ Tarayıcıda oyna](https://quacktastic.github.io/ev-genci/)** (telefonda da çalışır)

Tarayıcı, PS Vita ve Linux için ev yapımı bir oyun. Odasından yayın yapan, gıcık, kibirli ve hep bahanesi olan bir ev gencini yönetirsin: hesabı ödemeden kaçar, scooter sürer, bulaşıkçılara bağırır, trollere terlik atar.

Kurgu bir parodidir. Hiçbir kişi, marka veya platformla bağlantısı yoktur.

![Ana menü](ekranlar/menu.png)

| | |
|---|---|
| ![Ev gencim](ekranlar/ev-gencim.png) | ![KLİK paneli](ekranlar/klik-panel.png) |
| ![Bölüm haritası](ekranlar/bolum-haritasi.png) | ![Gece turu](ekranlar/gece-turu.png) |
| ![Mağaza](ekranlar/magaza.png) | ![Oda yayını](ekranlar/oda-yayini.png) |

## Modlar
- **Hesap Lütfen:** Ye, garsonları atlat, kapıya ulaş, sonra scooter'la ya da koşarak kurtul. 4 semtte 12 mekan, hepsinin bir de gece turu var: 24 bölüm, 72 yıldız.
- **Scooter:** Makas, 360 dönüş ve atlayışlarla kombo yap, turboyla arabaları uçur.
- **Yıka Bulaşıkları!:** Bulaşıkçıların başında dur, kaytarana bağır, temiz tabağı onayla.
- **Oda Yayını:** Troller sohbetten masaya fırlar, terlikle uçur. Üstüne Laf ile puanı katla.
- **Onegle:** Her yabancı ayrı bir mini oyun.

## Hesap Lütfen: bölümler
Köşe dönercisinden Saray Sofrası'na kadar her mekanın kendi menüsü, patronu, haritası ve kuralı var: ıslak zemin, ele veren kedi, içine saklanılan duman, güvenlik kamerası, kilitli kapı, karanlık. Her bölümde üç yıldız var: kaç, hesabı hedefe ulaştır, bölümün özel hedefini yap. Yeni semtler yıldızla açılır. Üst üste kaçtıkça seri büyür ve yayın geliri artar.

## Kendi ev gencini yap
Ana menüde **Kare** (PC: Z). İsim, cilt, saç, saç rengi, sakal, kıyafet, kıyafet rengi ve aksesuar değişir; beş modda da o görünür. Bazı saç renkleri ve kıyafetler oynadıkça açılır.

## KLİK
Ana menüde **Üçgen** (PC: V). Oyundaki yayın uygulaması. Her mod bir yayındır; iyi oynadıkça takipçi gelir, batırınca gider, yarıda bırakırsan küserler. Oyun kapalıyken de hesap yaşar. Her şey oyunun içinde üretilir, internete bağlanmaz ve gerçek para yoktur.

- **Gelir:** bağış, abone, reklam ve sponsor. Hepsi cüzdana girer.
- **Mağaza:** kamera, mikrofon, bilgisayar, terlik, scooter gibi üç kademeli 10 ekipman (hepsinin oyuna etkisi var), kıyafet ve aksesuarlar.
- **Başarımlar:** 38 tane, para ve ödül verir. Bazı kıyafetler ve ekipmanların son kademesi satılmaz, sadece buradan kazanılır.

## Tuşlar
| Vita | PC |
|---|---|
| Yön / sol analog | Yön tuşları |
| X | X, Boşluk, Enter |
| O | C, Backspace |
| Kare | Z |
| Üçgen | V |
| START | P, Esc |

Her modun tuşları başlamadan önceki ekranda yazar. Zorluk da orada seçilir.

## Tarayıcı sürümü
`docs/index.html` oyunun tamamıdır: tek dosya, internete bağlanmaz. Telefonda ekrandaki tuşlarla, bilgisayarda klavyeyle ya da oyun koluyla oynanır. Kayıt o tarayıcıda durur; site verileri silinirse gider.

Yeniden üretmek için `make web` (Zig 0.13 gerekir: `pip install ziglang==0.13.0`).

## Derleme
- **PC (Linux):** `make oyna` (gcc, libX11, ses için `aplay`)
- **PS Vita:** `make vita` → `vita/evgenci.vpk` (VitaSDK ya da Docker). HENkaku/Enso kurulu Vita'ya VitaShell ile kurulur.
- **Testler:** `make test`

Oyun kodu platformdan bağımsız C'dir: `src/main_pc.c`, `src/main_vita.c` ve `src/main_web.c` dışındaki her şey ortaktır.

## Müzik
Bütün parçalar oyunun içinde nota olarak çalınır (`src/audio.c`). Menüye kendi şarkını koymak için: `make muzik DOSYA=/yol/sarki.mp3 BAS=30 SURE=90`. `muzik/` klasörü depoya girmez; hakkı sende olmayan bir şarkıyla derlediğin paketi paylaşma.

Kayıt: Vita'da `ux0:data/evgenci.sav`, PC'de çalışılan klasördeki `evgenci.sav`.
