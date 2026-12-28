# Yörünge Lab

[Belge rehberi](docs/README.md) · [Sürüm geçmişi](CHANGELOG.md) · [Sürüm politikası](docs/SURUMLER.md)

Yörünge Lab, geliştirmeye başladığımız **mathot** motorunun ilk oyunu.
[Ayrı motor deposundaki taslak](https://github.com/bigsidechannel/mathot/blob/main/docs/TASLAK.md) önce 2D çizimi, ileride 3D’ye genişlemeyi
öngörüyor. Aşağıdaki çalıştırma adımları mevcut prototip içindir.

**Yeni oturum** — Motor geliştirmesi için [mathot devir rehberini](https://github.com/bigsidechannel/mathot/blob/main/docs/DURUM.md) kullan. Oyun için [Yörünge Lab devir rehberini](docs/DURUM.md) oku.

[Tasarım soruları](docs/TASLAK.md) · [Hatalardan öğrenme](docs/DERSLER.md) · [Kaynak ihtiyaçları](docs/IHTIYACLAR.md)

[Proje durumu](docs/DURUM.md) · [Kararlar](docs/KARARLAR.md) · [Açık işler](https://github.com/bigsidechannel/yorunge-lab/issues) · [Yeni fikir](https://github.com/bigsidechannel/yorunge-lab/issues/new?template=fikir.yml) · [Hata bildir](https://github.com/bigsidechannel/yorunge-lab/issues/new?template=hata.yml)

Kapsülü on iki görevlik kampanyada, sonsuz/günlük modlarda veya kendi
tasarladığın Görev Atölyesi bölümünde yeşil iniş bölgesine indir.
Sol ve sağ oklar açıyı (20–70°), yukarı ve aşağı oklar hızı (8–13 m/s) değiştirir.
Boşluk veya Enter ile fırlat. İsabetten sonra aynı tuşla ilerle ya da oklarla
aynı görevde deneye devam et. **M** ile ana menüyü aç/kapat, **1–8 / 9 / 0 / - / =** ile
on iki görevden birini seç, **N** ile sonsuz rastgele görev modunu, **D** ile
Günlük Meydan Okumayı, **B** ile etkileşimli **Görev Atölyesini** aç (atölyede
**1–6** araçlar, **X** kuyu yönü, **Z** temizle, **O / U** kaydet/yükle).
**T** ile tam yörünge kılavuzunu, **K / V** ile `mathot` tekrar kaydını
kaydet/doğrula. Fareyle oyun alanında sürükleyip bırakarak doğrudan nişan alıp
fırlatabilirsin; **R** sıfırla, **F** hız filtresi, **L** TR/EN dil, **C** yüksek
karşıtlık, **G** yerçekimi (Dünya/Mars/Ay), **W** rüzgar, **P** son atış tekrarı,
**E** CSV dışa aktarma, **S** ses aç/kapat. Motorlu derlemede profil ve atölye
kayıtları `mathot` `MtSave` (`yorunge_profil.mtsave`, `yorunge_atolye.mtsave`)
ile saklanır (`yorunge_profil.dat` uyumluluğu korunur). `--bench` ile 180
karelik Görev 9 performans ölçümü alınabilir. Oyun kumandası desteklenir. Esc ile çık.

## Matematik deneyi

**Hız sabitken açı, hedefe olan yatay hatayı nasıl değiştirir?**
İlk görevde hızı 10 m/s tutarak 25°, 35°, 45°, 55° ve 65° açılarını dene.
Hangi iki açı aynı menzili veriyor? Tahminini grafikteki sonuçlarla karşılaştır.

Modelde hava direnci yoktur, yerçekimi ivmesi 10 m/s² alınır. Başlangıç
ve iniş yüksekliği sıfırdır. Açı θ, hız v için uçuş denklemi
**y = −5x² / (v cos θ)² + x tan θ** olur. Kapsül bir noktadır.
Engel, verilen x konumundaki dikey doğru parçasıdır. Kapsülün bu parçaya
değmesi atışı bitirir. Yatay hata, durma konumu ile hedef merkezinin
x koordinatları arasındaki mutlak farktır.

Grafik mevcut görevdeki son 12 atışın hatasını ve ortalamasını gösterir.
Turuncu çarpışmayı, mavi hedef dışına inişi, yeşil isabeti gösterir.
Kayıtlar görev değişince veya uygulama kapanınca silinir.

## Derleme

C23 destekli derleyici, CMake 3.25 veya üstü, Ninja, pkg-config, Cairo, SDL3 (3.2+) ve Vulkan
geliştirme paketleri gerekir. Çalıştırmak için Vulkan sürücüsü gerekir.

```sh
# Proje dizininde çalıştırın
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
./build/matematik
```

## mathot ile derleme

Varsayılan prototip motoru indirmeden çalışır. İki özel depoya erişimi
olan ortamda [v1.21.0](https://github.com/bigsidechannel/mathot/releases/tag/v1.21.0)
bağlantısını ayrı derleme dizininde sına. Ayrıca C++17 derleyicisi,
SDL3 3.4.22, Vulkan 1.3 veya üstü ve glslc gerekir. Motor yapılandırması
VMA 3.5.0 başlığını indirip sağlama toplamını denetler.

```sh
git submodule update --init -- external/mathot
cmake -S . -B build-engine -G Ninja -DCMAKE_BUILD_TYPE=Debug -DYORUNGE_MATHOT=ON
cmake --build build-engine
ctest --test-dir build-engine --output-on-failure
./build-engine/matematik --engine-version
./build-engine/matematik --smoke
```

Beklenen çıktı `mathot 1.21.0`. Sürüm sorgusu pencere açmaz. Motorlu derlemede
[girdi eşleme ve 10 ms fizik adımı](src/controls/README.md) kullanılır.
Tuşlar ve sunum korunur. Dal güncellemelerinden sonra
alt modül komutunu tekrarla. CI, sabit commit'i ve bağımsız prototipi
denetler. Motorlu derleme iki depoya erişimi olan temiz klonda sınanır.

## Motorlu pencere testi

Pencere yöneticisi olan bir masaüstünde %100 ölçekle, 1200 × 760
istemci alanına yer açarak çalıştır. Linux'ta X11 için
`export SDL_VIDEO_DRIVER=x11` kullan. [Windows gereksinimleri](docs/IHTIYACLAR.md)
ayrı kayıtlıdır.

```sh
cmake -S . -B build-engine -DYORUNGE_MATHOT=ON -DYORUNGE_GPU_TESTS=ON
cmake --build build-engine
ctest --test-dir build-engine --output-on-failure
./build-engine/matematik --smoke
```

Dört test geçmeli. [Pencere testi](src/display/README.md) gerçek GPU
çıktısını okur. Motorlu `--smoke` nişan, uçuş ve sonuç karelerini sunar.

Windows x64 üzerinde CTest kurulu değilse aynı test programlarını
[Windows betiğiyle](scripts/windows-test.cmd) çalıştırabilirsin.
`cmd.exe` içinde motorlu Release çıktı dizinini ver.

```bat
scripts\windows-test.cmd build-engine
```

Sürüm satırında `mathot 1.21.0` ve sonda `PASS` beklenir. Betik ilk
başarısız komutta durur. [Sınanan ortam](docs/IHTIYACLAR.md) yazılımsal
Vulkan kullanır.

## Aygıtsız ses testi

Oyuncuya ses çalınmaz. Motor alt modülü hazırken ayrı bir dizinde
[test programını](tests/audio_test.c) çalıştır. Bu seçenek mathot'un
dosya ve ses desteğini açar. Yapılandırma sırasında motor tomlc17,
stb_image ve miniaudio 0.11.26 kaynaklarını indirip sağlama toplamlarını
doğrular. Test için ses aygıtı veya açık pencere gerekmez.

```sh
cmake -S . -B build-audio -G Ninja -DCMAKE_BUILD_TYPE=Release -DYORUNGE_MATHOT=ON -DYORUNGE_AUDIO_TESTS=ON
cmake --build build-audio
ctest --test-dir build-audio -R engine.audio --no-tests=error --output-on-failure
```

`engine.audio` ilk 100 ms boyunca sessizliği, sonraki 100 ms boyunca
iki kanalda sinyali, durdurmadan sonra kalan 2,8 saniyede sessizliği
ve tek atış sonucunu doğrular. GPU testi de açıksa toplam beş test vardır.

## Performans

[Ölçüm komutları ve sonuçlar](docs/PERFORMANS.md) aynı atışta
prototip ile motorlu sunumu karşılaştırır. Ölçüm araçları isteğe bağlıdır.

## Kod yapısı

- `src/game.c` hedefleri ve hareket kurallarını yönetir. SDL ve Vulkan bağımlılığı yoktur.
- `src/main.c` pencereyi açar, SDL olaylarını oyun eylemlerine çevirir ve kareleri sunar.
- `src/view.c` oyun durumunu 1200 × 760 mantıksal alanda çizer. Pencere boyutu değiştiğinde en boy oranı korunur.
- `tests/game_test.c` uçuşu, çarpışmayı, deney kaydını ve görev geçişlerini denetler.

Motorlu hedefte [display](src/display/README.md) pencereyi ve Vulkan sunumunu mathot ile yönetir.
Bağımsız prototipte çizim SDL_Renderer üzerinden zorunlu Vulkan arka ucuyla yapılır. SDL3 aygıtı,
sunum zincirini ve komut tamponlarını yönetir. Uygulama Vulkan API üzerinden
fiziksel aygıt bilgilerini okuyup terminale yazar. Cairo, metinleri ve grafikleri SDL dokusuna çizer. Yazı tipi olarak DejaVu Sans önerilir.

## Grafik testi

`./build/matematik --smoke` üç kare sunup kapanır. Bu makinede masaüstü
olmadan Mesa yazılım sürücüsü ve Vulkan doğrulama katmanıyla çalıştırmak için

```sh
SDL_VIDEO_DRIVER=offscreen \
VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.x86_64.json \
VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation \
./build/matematik --smoke
```

## Yeni bilgisayarda veya sohbette devam etme

Özel depoya erişimi olan bir hesapla ilk kez kurarken

```sh
git clone https://github.com/bigsidechannel/yorunge-lab.git
cd yorunge-lab
bash scripts/durum.sh
codex
```

Mevcut bir kopyada doğrudan proje köküne geç. Yerel değişikliklerini kontrol
et ve temiz bir dalda `git pull --ff-only` ile güncelle.

Her küçük adımı test edip commit ve push ile paylaş. Ardından
`bash scripts/senkron-kontrol.sh` çalıştır. Betik yalnızca kontrol eder.
Çıkış kodu 0 temiz ve eşit, 1 farklı veya kaydedilmemiş, 2 uzak dalın
doğrulanamadığı durumları gösterir. Arka planda otomatik gönderim yapılmaz.

Fikirler ve hatalar GitHub Issues üzerinde tutulur. Yeni kayıt açmadan önce
kapalı işleri de ara. Çevrimdışı kayıtlar için [bekleyenleri](docs/BEKLEYEN.md)
kullan. Durum betiği GitHub CLI varsa canlı listeyi de okur. Oturumlar
arasında aktarım için değişikliklerin commit edilip GitHub'a gönderilmesi
gerekir. Oyun içi atış geçmişi bu sistemden bağımsızdır.
