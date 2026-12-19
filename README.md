# Yörünge Lab

Kapsülü üç görevde yeşil iniş bölgesine indir. Turuncu engelin üstünden geçmen gerekir.
Sol ve sağ oklar açıyı (20–70°), yukarı ve aşağı oklar hızı (8–13 m/s) değiştirir.
Boşluk veya Enter ile fırlat. İsabetten sonra aynı tuşla ilerle ya da oklarla
aynı görevde deneye devam et. Esc ile çık.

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

## Kod yapısı

- `src/game.c` hedefleri ve hareket kurallarını yönetir. SDL ve Vulkan bağımlılığı yoktur.
- `src/main.c` pencereyi açar, SDL olaylarını oyun eylemlerine çevirir ve kareleri sunar.
- `src/view.c` oyun durumunu 1200 × 760 mantıksal alanda çizer. Pencere boyutu değiştiğinde en boy oranı korunur.
- `tests/game_test.c` uçuşu, çarpışmayı, deney kaydını ve görev geçişlerini denetler.

Çizim SDL_Renderer üzerinden zorunlu Vulkan arka ucuyla yapılır. SDL3 aygıtı,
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

## GitHub

İlk yayın için GitHub CLI ile organizasyonda depo oluşturma yetkisi olan
hesaba giriş yapıp proje kökünde `./scripts/publish.sh` çalıştırın.
Betik özel `bigsidechannel/yorunge-lab` deposunu oluşturur veya mevcut
özel depoyu kullanır. Yerel main dalını gönderip uzak dal takibini kurar.
Sonraki değişikliklerde önce `git pull --ff-only` ile güncelleyin,
testlerden sonra değişiklikleri kaydedip `git push` ile gönderin.
GitHub Actions her gönderimde ve birleştirme isteğinde testleri çalıştıracak
şekilde yapılandırılmıştır.
