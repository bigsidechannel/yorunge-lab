# Yörünge Lab sürüm geçmişi

## Yayımlanmamış

## 2.1.0 — 2026-12-28

Etkileşimli Görev Atölyesi (özel bölüm editörü), `mathot` `MtSave` bütünlük doğrulamalı kayıtlar, `MtEventBus` olay veri yolu, `MtTween` kamera geçişleri, `MtLight2` 2B görüş hattı aydınlatması, yeni RTX 5070 performans ölçümü ve 3 işli ASan/UBSan CI:

- **Görev Atölyesi (`B` tuşu / menü düğmesi)**: Oyuncular kendi yörünge
  bölümlerini doğrudan grafik alanına tıklayarak tasarlayabilir (`[1]` Hedef,
  `[2]` Çekim/İtme Kuyusu, `[3]` Duvar, `[4]` Sekme Platformu, `[5]` Yıldız,
  `[6]` Nişan/Atış; `[X]` Kuyu yönü, `[Z]` Temizle, `[O]/[U]` Kaydet/Yükle).
- **`mathot` `MtSave` profil ve atölye kalıcılığı (`src/storage/`)**: Profil
  (`yorunge_profil.mtsave`, eski `yorunge_profil.dat` uyumlu) ve özel atölye
  bölümleri (`yorunge_atolye.mtsave`) sürümlü ve sağlama toplamlı biçimde
  saklanır; bozuk kayıtlar güvenle reddedilir.
- **`MtEventBus`, `MtTween` ve `MtLight2` (`src/engine_main.c`, `src/display/`,
  `src/storage/`)**: Oynanış ses olayları dinamik bellek ayırmayan `MtEventBus`
  FIFO kuyruğuyla dağıtılır; isabet/çarpışma anlarında `MtTween` (`OUT_BACK` /
  `OUT_QUAD`) yumuşak kamera ölçeği oynatılır; `MtLight2` + `MtOccluder2`
  engel gölgelerini hesaplayarak iniş bölgesi aydınlatmasını üretir.
- **Karşılaştırmalı `--bench` ve 3 işli CI**: Hem prototip hem motorlu sürümde
  `--bench` ile 180 karelik Görev 9 ölçümü eklendi (`docs/PERFORMANS.md`);
  GitHub Actions akışına `Engine ASan/UBSan` işi eklendi.

## 2.0.0 — 2026-12-28

2B çekim kuyusu fiziği (RK2), 12 görevlik tam kampanya, çoklu yıldız, hareketli kapı, günlük meydan okuma, `MtReplayLog` tekrar kaydı, çift GPU parçacık havuzu ve `mathot` motorlu CI:

- **2B Çekim kuyusu ve 12 görevlik kampanya (`src/game.c`)**: Çekici gezegen
  sapanı (`Görev 9 · Çekim Sapanı`), itici çekirdek (`Görev 10 · İtici Çekirdek`),
  dikey hareketli yörünge kapısı (`Görev 11 · Asansör Geçit`) ve sekme + çekim
  kuyusu + hareketli hedef finali (`Görev 12 · Yörünge Ustası`) eklendi.
  Görev başına 1–3 toplanabilir enerji yıldızı ve canlı uçuş telemetrisi eklendi.
- **Günlük Meydan Okuma (`D` tuşu / menü düğmesi)**: Tarihe göre deterministik
  çözülebilir günlük görev ve `YL4` profil kaydı (`YL1`/`YL2`/`YL3` uyumlu).
- **Deterministik tekrar kaydı (`MtReplayLog`, `K`/`V`)**: `mathot` `net_replay.h`
  ile zaman damgalı girdiler `yorunge_replay.mtrep` olarak kaydedilip baştan
  birebir doğrulanabilir.
- **Çift GPU parçacık havuzu ve `MtAudioMixer`**: İtici izi ve patlama/yıldız/
  çekim parıltısı ayrı `MtParticlePool2` havuzlarında çizilir; `well.wav` ve
  `fanfare.wav` `MtAudioMixer` SFX kanalıyla çalınır.
- **Çift işli GitHub Actions CI**: Herkese açık depoda hem bağımsız prototip
  hem de `mathot 1.43.0` motorlu derleme (`ctest` + `offscreen` `llvmpipe`
  `--smoke`) otomatik sınanır.

## 1.5.0 — 2026-12-28

Fareyle sürükle-bırak nişan alma, zıplama platformu (sekme), hareketli hedef, 8 görevlik kampanya ve sonsuz rastgele görev modu:

- **Fareyle nişan alma ve menü tıklaması (`src/game.c`, `src/engine_main.c`)**:
  Oyun alanında fareyle sürükleyerek açı ve hızı doğrudan vektörle ayarlama,
  bırakınca fırlatma; Fırlat düğmesine ve menüdeki görev kartlarına fareyle
  tıklama eklendi.
- **Zıplama platformu ve hareketli hedef (Görev 7–8)**: *Sekme Vadisi*nde
  camgöbeği yaylı platform (`bounce.wav` + GPU sekme kıvılcımı, 2. parabol
  yayı) ve *Hareketli İstasyon*da salınan iniş bölgesi eklendi.
- **Sonsuz rastgele görev modu (`N` tuşu / menü düğmesi)**: Deterministik
  üreteçle her seferinde çözülebilir yeni görevler üretir; seri ve en iyi seri
  `YL3` profil dosyasında saklanır (`YL1`/`YL2` geriye uyumlu).

## 1.4.0 — 2026-12-28

6 görevlik kampanya, yörünge kapısı, bonus enerji yıldızları, 3 yıldız/puan sistemi, kılavuz yayı ve `mathot` GPU parçacık/kamera sarsıntı katmanı:

- **6 görev ve yeni engeller (`src/game.c`)**: İlk 3 göreve ek olarak *İkiz Kanyon* (duvar + yörünge kapısı), *Rüzgar Koridoru* (varsayılan `-1 m/s` rüzgar) ve *Mars Yörüngesi* (varsayılan Mars yerçekimi `3.71 m/s²` + yörünge kapısı) eklendi.
- **Bonus enerji yıldızları, 3 yıldız ve puan**: Her görevde parabol üzerinde toplanabilir altın yıldız, `star.wav` ses efekti, isabet hassasiyetine göre `1–3` yıldız ve puanlama (`YL2` profil kaydı, eski `YL1` ile geriye uyumlu).
- **Nişan kılavuz yayı (`T` / `Back`)**: Kısa nişan yayı ile tam parabol kılavuzu arasında geçiş.
- **Gerçek `mathot` GPU FX (`src/display/display.c`)**: `MtParticlePool2` (itici izi, yıldız parıltısı, çarpışma kıvılcımı, isabet patlaması) ve `MtCameraRig2` (fırlatma/çarpışma/isabet kamera sarsıntısı) tek toplu `mt_renderer_sprites` çağrısıyla Vulkan üzerinde çizilir.

## 1.3.0 — 2026-12-28

`mathot v1.43.0` motor geçişi, canlı ses efektleri, motorlu kumanda yolu, canlı parabol analitiği ve profil kalıcılığı:

- **Motor geçişi (`mathot 1.43.0`)**: `external/mathot` alt modülü `63af0a5`
  sürümüne yükseltildi; CMake ve CI sabitlemesi güncellendi.
- **Canlı ses efektleri (`src/sound`)**: `mathot` `MtVfs`, `MtResources` ve
  `MtAudio` ile `assets/audio/` içindeki prosedürel `launch.wav`, `hit.wav`,
  `block.wav` ve `miss.wav` efektleri canlı oyunda tetiklenir; **S** tuşu
  sessiz kipi açar/kapatır. Aygıtsız testler `tests/audio_test.c` ile doğrulanır.
- **Motorlu kumanda yolu (`src/controls`)**: `mt_input_bind_gamepad`,
  `mt_input_gamepad_connect/disconnect` ve `mt_input_push_gamepad` bağlandı;
  `SDL_OpenGamepad` açma/kapama döngüsü hem motorlu hem prototip yolda düzeltildi.
- **Canlı parabol analitiği ve profil kaydı**: `game_parabola_analytics`
  tepe yüksekliği ve uçuş süresi sağ panelde canlı gösterilir; `yorunge_profil.dat`
  açılışta yüklenir ve çıkışta kaydedilir.

## 1.2.0 — 2026-12-20

Parabol tepe noktası / uçuş süresi analitiği ve `mathot v1.31.0` motor geçişi:

- **Parabol analitik özeti (`game_parabola_analytics`)**: Seçili açı, hız,
  yerçekimi (Dünya/Mars/Ay) ve rüzgar için tepe noktası `(x_peak, y_peak)`,
  tepeye ulaşma süresi `t_peak`, toplam uçuş süresi `t_flight` ve yatay menzil
  `range_x` analitik olarak hesaplanır ve `tests/game_test.c` ile doğrulanır.
- **Motor geçişi**: `external/mathot` alt modülü `v1.31.0` (`4eb71b6`)
  sürümüne yükseltildi (`tween.h`, `noise.h`, `physics2_ext.h`, `spatial2.h`,
  `spline.h`, `events.h` dahil).

## 1.1.0 — 2026-12-20

Yerçekimi/rüzgar laboratuvarı, atış tekrarı, CSV dışa aktarım ve `mathot v1.21.0` geçişi:

- **Yerçekimi ve rüzgar laboratuvarı**: **G** tuşuyla Dünya (`10.0`), Mars (`3.71`) ve Ay (`1.62 m/s²`), **W** tuşuyla yatay rüzgar (`0`, `+1`, `-1 m/s`) seçimi.
- **Son atış tekrarı (Replay)**: **P** tuşuyla kayıtlı son atışın açı ve hızıyla uçuşu yeniden oynatma (`replay_last_shot`).
- **CSV dışa aktarım**: **E** tuşuyla 11. sınıf matematik raporu için deney verilerini `yorunge_deney.csv` olarak kaydetme (`game_export_csv`).
- **Son kullanıcı paketleyici ve motor geçişi**: `scripts/paketle-oyun.sh` eklendi, `external/mathot` alt modülü `v1.21.0` (`45a8aaa`) sürümüne yükseltildi.

## 1.0.0 — 2026-12-20

İlk tam kararlı oyun sürümü ve `mathot v1.18.0` geçişi:

- **Çoklu dil (TR/EN)**: **L** tuşuyla Türkçe ve İngilizce arasında anında geçiş.
- **Erişilebilirlik renk kipi**: **C** tuşuyla yüksek karşıtlık / renk körlüğü uyumlu palet.
- **Profil ve ilerleme kaydı**: Görev tamamlama ve en iyi yatay hata takibi ile sağlama toplamlı profil kaydetme/yükleme (`game_save_profile`, `game_load_profile`).
- **Oyun kumandası desteği**: D-Pad ve A/B/X/Y/Start tuşları.
- **Motor geçişi**: `external/mathot` alt modülü `v1.18.0` (`e3cce0c`) sürümüne yükseltildi; bağımsız prototip ve motorlu derleme (`4/4`) doğrulandı.

## 0.2.0 — 2026-12-20

Oyuncu özelliklerini ve görsel sunumu genişleten sürüm (`#1`, `#2`, `#3`, `#4`):

- **#1 Sabit hız karşılaştırması**: Deney ekranına hız filtresi (**F** tuşu) eklendi. Örneklem büyüklüğü ve ortalama mutlak yatay hata yalnızca seçilen hızdaki atışlardan hesaplanır; boş küme açıkça bildirilir. `10 m/s` ile `35°` ve `55°` simetrik menzil eşitliği `tests/game_test.c` içinde doğrulandı.
- **#2 Ana menü ve görev seçimi**: **M** ile açılan ana menü, **1 / 2 / 3** ile doğrudan temiz kayıtlı görev seçimi ve **R** ile görevi yeniden başlatma eklendi.
- **#3 Kapsül ve uzay sahnesi**: Parabol teğetine göre yönlenen özgün kapsül çizimi, uçuşta itici alevi/parçacık izi, temas anında kıvılcım halkası ve düşük opaklıklı uzay arka planı eklendi. Fizik kuralları korunur.
- **#4 CI bakımı**: `.github/workflows/ci.yml` içinde `actions/checkout@v5` sürümüne geçildi.
- #9 İsteğe bağlı motor bağlantısı mathot 1.0.0 sürümüne taşındı.
  Oyun davranışı korundu. [Doğrulama](docs/DURUM.md).

- #8 İki Vulkan yoluna ortak [performans ölçümü](docs/PERFORMANS.md)
  eklendi. Yalnız test ve belge değiştiği için oyun 0.1.0 kaldı.

- #8 mathot v0.5.0 ile aygıtsız ses ve sessizlik testi eklendi.
  Fedora 45 üzerinde sınandı. Yalnızca test kapsamı değiştiği için
  oyun sürümü 0.1.0 kaldı.

- #7 İsteğe bağlı derlemede pencere ve Vulkan sunumu mathot v0.5.0'a
  geçti. Fedora 45 X11 ve Windows 10
  x64 llvmpipe ile doğrulandı. Windows test betiği eklendi. İç geçiş
  oyuncu özelliklerini değiştirmediğinden oyun sürümü 0.1.0 kaldı.

- #6 Motorlu derlemede mathot v0.5.0 ile tuş eşleme ve 10 ms sabit adım
  eklendi. Fedora 45 üzerinde iki Vulkan sürücüsüyle sınandı. Oyun kuralları
  ve oyuncu kontrolleri korunduğu için iç geçişte sürüm 0.1.0 kaldı.

- #5 İlk motor bağlantısı. Önceden bağımlılık yoktu. mathot v0.5.0
  (`0db8e70822369ec4ce4f0ad6610b79671d06ec6f`) isteğe bağlıdır.
  Fedora 45, llvmpipe ve NVIDIA RTX 5070 Laptop ile doğrulandı.
  Windows oyunu sınanmadı. İç bağlantı değişikliği nedeniyle oyun 0.1.0 kalır.

## 0.1.0 — 2026-12-19

İlk etiketlenen oynanabilir prototip. CMake'deki mevcut sürüm korunuyor.

- Üç görevde açı ve hız ayarı, parabol önizlemesi ve engel çarpışması.
- Son 12 denemenin yatay hata grafiği ve ortalama hata.
- Linux üzerinde oyun mantığı ve Vulkan sunum testi. Windows doğrulaması bekliyor.
- SDL3, Cairo ve Vulkan kullanılıyor. Henüz mathot bağımlılığı yok.
