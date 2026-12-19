# Yörünge Lab

## Oyun tasarımı

Bir araştırma kapsülünü engellerin üzerinden geçirip hedef bölgeye indir.
Oyuncu y = ax² + bx + c eğrisinin katsayılarını değiştirir ve uçuşu başlatır.
Hedef, dairesel iniş alanının içinde kalmaktır. Denemeler kaydedildikçe
“Fırlatma açısı hedefe uzaklığı nasıl etkiliyor?” sorusu için aynı başlangıç
hızı ve yükseklikte toplanan veriler grafik üzerinde karşılaştırılır.

Bu mekanikler plan aşamasında. Şu an koordinat alıştırması çalışıyor.

## İlk prototip

C23 ve SDL3 ile hazırlanan bu başlangıç sahnesinde ok tuşlarıyla verilen
(x, y) noktasına git. Yukarı hareket y değerini artırır. Hedefe ulaşınca
Enter ile ilerle. R seni başlangıç noktasına döndürür. Esc pencereyi kapatır.
Beşinci hedeften sonra ilk hedefe dönülür.

## Derleme

C23 destekli derleyici, CMake 3.25 veya üstü, Ninja, SDL3 (3.2+) ve Vulkan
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
- `src/view.c` oyun durumunu 960 × 600 mantıksal alanda çizer. Pencere boyutu değiştiğinde en boy oranı korunur.
- `tests/game_test.c` sınırları, sıfırlamayı ve hedef geçişlerini denetler.

Çizim SDL_Renderer üzerinden zorunlu Vulkan arka ucuyla yapılır. SDL3 aygıtı,
sunum zincirini ve komut tamponlarını yönetir. Uygulama Vulkan API üzerinden
fiziksel aygıt bilgilerini okuyup terminale yazar. Yazılar geçici olarak
SDL_RenderDebugText ile ASCII biçiminde çizilir.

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
