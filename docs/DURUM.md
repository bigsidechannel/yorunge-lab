# Yörünge Lab · 28 Aralık 2026

**Güncel teslim (`2.1.0` · `mathot 1.43.0` `63af0a5`):**

- Etkileşimli **Görev Atölyesi (`B`)** eklendi: kullanıcılar grafik alanına
  tıklayarak hedef, çekim/itme kuyusu, duvar, sekme platformu ve yıldız
  yerleştirip anında test atışı yapabiliyor ve özel bölümlerini kaydedip
  yükleyebiliyor.
- `src/storage/` modülü ile `mathot` **`MtSave`** (sağlama toplamlı profil ve
  atölye kaydı), **`MtLight2`/`MtOccluder2`** (2B görüş hattı hedef
  aydınlatması), **`MtEventBus`** (ses/olay pub-sub dağıtımı) ve **`MtTween`**
  (isabet/çarpışma yumuşak kamera ölçeği) entegre edildi ve `engine.storage`
  testiyle sınandı.
- RTX 5070 X11 üzerinde 180 karelik Görev 9 `--bench` ölçümü yenilendi
  (`docs/PERFORMANS.md`): prototip medyan `52,537 ms`, `mathot 1.43.0` medyan
  `6,943 ms` (`p95 7,592 ms`).
- GitHub Actions CI akışı 3 işe genişletildi: `Prototype (standalone)`,
  `Engine (mathot 1.43.0)` ve `Engine ASan/UBSan (mathot 1.43.0)`.

**Önceki teslim (`2.0.0` · `mathot 1.43.0` `63af0a5`):**

- Oyun tam 12 görevlik kampanyaya (çekim sapanı, itici çekirdek, hareketli
  asansör kapısı, final kombinasyonu), çoklu yıldıza (1–3), Günlük Meydan
  Okuma (`D`) moduna, canlı uçuş telemetrisine ve 3×4 menüye taşındı.
- `mathot` `MtReplayLog` (`K`/`V` tekrar kaydı/doğrulama), `MtAudioMixer`
  (`well.wav`, `fanfare.wav`) ve çift `MtParticlePool2` GPU parçacık havuzu
  bağlandı.
- `.github/workflows/ci.yml` herkese açık depoda hem bağımsız prototipi hem de
  tam `mathot 1.43.0` motorlu derlemeyi otomatik çalıştıracak biçimde genişletildi.

**Önceki teslim (`1.5.0` · `mathot 1.43.0` `63af0a5`):**

- `mathot` #26 ölçüm kararına uyularak yeni doku güncelleme API'si eklenmeden
  oyun 8 görev + sonsuz rastgele moda genişletildi: fareyle sürükle-bırak
  nişan alma ve menü tıklaması, *Sekme Vadisi* zıplama platformu (`bounce.wav`
  + GPU sekme parçacıkları), *Hareketli İstasyon* salınan hedefi, `N` sonsuz
  mod (en iyi seri kaydı, `YL3`/`YL2`/`YL1` profil uyumluluğu).
- Fedora 45, RTX 5070 Laptop, X11 ve offscreen `llvmpipe`, tek işçi: prototip
  1/1 + `--smoke`, motorlu Debug 5/5, ASan/UBSan+LSan 4/4 (sıfır sızıntı) ve
  Release paket doğrulandı.

**Önceki teslim (`1.4.0` · `mathot 1.43.0` `63af0a5`):**

- Oyun 3 görevli prototipten 6 görevlik kampanyaya büyütüldü (yörünge kapısı, rüzgar koridoru, Mars yörüngesi, toplanabilir enerji yıldızları, 3 yıldız ve puanlama, `YL2`/`YL1` profil uyumluluğu, `T` kılavuz yayı).
- `src/display` katmanı `mathot` `MtParticlePool2` (GPU parçacık) ve `MtCameraRig2` (kamera sarsıntısı) ile tek toplu Vulkan sprite çizimine bağlandı; `assets/audio/star.wav` eklendi.
- Fedora 45, RTX 5070 Laptop, X11 ve offscreen `llvmpipe`, tek işçi: prototip 1/1 + `--smoke`, motorlu Debug 5/5 (`game`, `engine.audio`, `engine.display` GPU FX dahil, `engine.controls` 6 görev + kumanda, `engine.version`), ASan/UBSan+LSan 4/4 (sıfır sızıntı), Release paket doğrulandı.

**Önceki teslim (`1.3.0` · `mathot 1.43.0` `63af0a5`):**

- `external/mathot` alt modülü `v1.31.0` sürümünden güncel `v1.43.0` (`63af0a5`)
  sürümüne taşındı.
- `src/sound` modülü ile `mathot` `MtVfs` + `MtResources` + `MtAudio` üzerinden
  4 prosedürel WAV efekti (`launch`, `hit`, `block`, `miss`) ve `S` sessiz
  tuşu bağlandı.
- `src/controls` ve `src/engine_main.c` içine `mt_input_bind_gamepad` /
  `mt_input_push_gamepad` deterministik kumanda yolu eklendi; hem prototip hem
  motorlu yolda `SDL_OpenGamepad` yaşam döngüsü ve `yorunge_profil.dat` profil
  kalıcılığı bağlandı.
- `src/view.c` sağ panelde `game_parabola_analytics` tepe yüksekliği ve uçuş
  süresini gösterir.
- Fedora 45, RTX 5070 Laptop, X11, tek işçi: bağımsız prototip 1/1 + `--smoke`,
  motorlu Debug 5/5 (`game`, `engine.audio`, `engine.display`, `engine.controls`,
  `engine.version`) + `--smoke`, ASan/UBSan+LSan 4/4 ve Release paket doğrulandı.

## Önceki devir · 20 Aralık 2026

[Karar 014](KARARLAR.md#014) ile motor entegrasyonu başladı.
[Oyun v1.2.0](https://github.com/bigsidechannel/yorunge-lab/releases/tag/v1.2.0)
(`mathot v1.31.0` geçişi ve parabol tepe noktası / uçuş süresi analitiği
`game_parabola_analytics`) tamamlandı; motor sürümleri bağımsızdır. Üç görev,
analitik uçuş, engeller, Dünya/Mars/Ay yerçekimi, rüzgar, son atış tekrarı,
CSV dışa aktarım ve son 12 atışın grafiği korunur. [Açık tasarım soruları](TASLAK.md) duruyor.

## İlk bağlantı

[Oyun #5](https://github.com/bigsidechannel/yorunge-lab/issues/5)
mathot v0.5.0 alt modülünü sabitler. [Derleme](../README.md) için
motor seçeneğini aç. İlk bağlantıda oyun SDL3, Cairo ve SDL_Renderer Vulkan
arka ucunu kullandı. Bu aşamada Windows testi yapılmadı.

Fedora 45 Debug prototip 1/1, motorlu derleme 2/2 geçti. Her iki hedef
offscreen llvmpipe ve X11 NVIDIA RTX 5070 Laptop ile üçer kare sundu.
Khronos doğrulamasında hata görülmedi. Bu test görsel eşitliği ölçmez.

## Girdi ve sabit zaman

[Oyun #6](https://github.com/bigsidechannel/yorunge-lab/issues/6)
ile [kontroller](../src/controls/README.md) motorlu hedefe taşındı.
Fedora 45 GCC Debug ve Clang ASan/UBSan motorlu testleri 3/3 geçti.
Dört kare aralığında 20 tur aynı sonuçları verdi. İki sunum yolu tekrar
sınandı. CI bağımsız prototipi ve alt modül referansını kontrol ediyor.

## Pencere ve çizim

[Oyun #7](https://github.com/bigsidechannel/yorunge-lab/issues/7)
için [mathot sunumu](../src/display/README.md) eklendi. Fedora 45 X11
üzerinde llvmpipe ve RTX 5070 Laptop ile Debug ve Release 4/4 geçti.
İki sürücüde üç kare, boyut değişimi, küçültme ve dönüş doğrulandı.
NVIDIA açılış görüntüsünde prototiple farklı piksel sayısı sıfır.

[Windows 10 x64 doğrulamasında](IHTIYACLAR.md) Release ile dört
kontrol ve üç kare iki kez geçti. Sanal makinede yazılımsal Vulkan
sürücüsü llvmpipe kullanıldı. Windows fiziksel GPU performansı ölçülmedi.

## Ses ve performans

#7 kapandı. [Oyun #8](https://github.com/bigsidechannel/yorunge-lab/issues/8)
kapsamında [aygıtsız ses testi](../README.md#aygıtsız-ses-testi) eklendi.
Fedora 45 GCC Debug ve Release ile ekran olmadan ses testi geçti.
X11 llvmpipe ve RTX 5070 Laptop üzerinde iki profilde de 5/5 ve üç
karelik sunum geçti. Windows ses testi yapılmadı. Oyun sessiz kalır.

[Performans karşılaştırmasında](PERFORMANS.md) aynı RTX 5070 Laptop
üzerinde 708 kare ve 492 bekleme adımı ayrı sayıldı. Ölçülen medyan
süre prototipte 11,889 ms, mathot ile 6,953 ms oldu. Atışlar eşleşti.

## Güncel bağlantı ve sıradaki iş

[Oyun #9](https://github.com/bigsidechannel/yorunge-lab/issues/9) ile
[mathot v1.0.0](https://github.com/bigsidechannel/mathot/releases/tag/v1.0.0)
sabitlendi. [Karar 019](KARARLAR.md#019) geçerli. Fedora 45 üzerinde
bağımsız prototip 1/1 ve ekran dışı sunum geçti. X11 üzerinde NVIDIA
ve llvmpipe ile Debug ve Release ayrı ayrı 5/5 geçti. Her denemede
üç kare sunuldu. Windows'taki eski sonuçlar v0.5.0'a aittir.

Sonraki motor işi [mathot yol haritasındaki](https://github.com/bigsidechannel/mathot/blob/main/docs/YOL_HARITASI.md)
1.1.0 kamera dönüşümleri. Oyun #1–#4 ayrı önerilerdir.
