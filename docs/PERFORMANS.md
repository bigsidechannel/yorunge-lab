# Yörünge Lab sunum karşılaştırması

## 28 Aralık 2026 · Yörünge Lab 2.1.0 · Görev 9 (Çekim Sapanı)

`--bench` komutu ile Görev 9 (RK2 çekim kuyusu uçuşu, çift `MtParticlePool2`
parçacık havuzu, `MtCameraRig2`, `MtTween` ve `MtLight2` aktif) üzerinde 15
ısınma karesinin ardından 180 ardışık çizim+sunum karesi ölçüldü.

Fedora 45 X11, RTX 5070 Laptop GPU, GCC 16.2.1 Release, `1200 × 760` piksel:

| Sürüm | Medyan p50 (ms) | p95 (ms) | En düşük (ms) | En yüksek (ms) |
|---|---:|---:|---:|---:|
| Prototip (`SDL_Renderer` Vulkan) | 52,537 | 85,605 | 40,523 | 166,812 |
| `mathot 1.43.0` (`MtRenderer` Vulkan 1.3 + GPU FX) | 6,943 | 7,592 | 5,315 | 9,095 |

`mathot 1.43.0` yolu, çift GPU parçacık havuzu ve 2B aydınlatma dahilken bile
medyan kare süresinde prototipe göre yaklaşık 7,5× daha hızlı (`6,943 ms`, p95
`7,592 ms`) çalıştı.

---

## 20 Aralık 2026 · İlk sunum karşılaştırması (`mathot v0.5.0`)

[Oyun #8](https://github.com/bigsidechannel/yorunge-lab/issues/8)
kapsamında ilk görevde aynı atışı üç sunum ayarında çalıştırdık.
mathot v0.5.0 ile çizim ve sunum çağrılarının toplam medyanı varsayılan
prototipe göre 4,936 ms (%41,5) daha kısa sürdü. Bu sonuç tek bilgisayar
ve tek sahne için geçerlidir. Normal oyundaki 16 ms bekleme, girdi,
fizik, ilk açılış ve kapanış ölçüm dışında kaldı. Bu sürelerden oyuncunun
gördüğü FPS veya GPU yürütme süresi çıkarılamaz.

## Sonuçlar

Fedora 45 X11, 143,88 Hz, RTX 5070 Laptop, NVIDIA 620.85.02, GCC 16.2.1
Release, SDL3 3.4.22 ve 1200 × 760 piksel. Her iki programda Vulkan
yükleyicisinin aynı NVIDIA aygıtını seçtiği ayrı tanı koşusunda doğrulandı.

| Yol | Hazırlık p50 (ms) | Sunum p50 (ms) | Toplam p50 (ms) | Toplam p95 (ms) |
|---|---:|---:|---:|---:|
| SDL Vulkan, varsayılan VSync 0 | 11,775 | 0,140 | 11,889 | 13,894 |
| SDL Vulkan, VSync 1 | 11,755 | 0,104 | 11,870 | 13,346 |
| mathot Vulkan, FIFO | 3,039 | 3,819 | 6,953 | 8,060 |

Her satırda 12 atış, 708 çizilen kare ve süre dağılımına alınmayan 492
bekleme adımı var. Üç ayrı çalıştırmadaki toplam medyan aralıkları
sırasıyla 11,809–12,104, 11,776–11,941 ve 6,934–6,967 ms oldu.
p50 medyandır. p95 sıralı dizide yukarı yuvarlanan %95 konumudur.
Toplamlar her karede iki sürenin toplamı üzerinden hesaplandı.

- SDL hazırlığı Cairo çizimini, kalıcı dokunun güncellenmesini ve çizim
  komutunu kapsar. Sunumda `SDL_RenderPresent` çağrılır.
- mathot hazırlığı Cairo çizimini, ARGB8888 → RGBA8 dönüşümünü, yeni doku
  yüklemeyi ve eski başvurunun bırakılmasını kapsar. Sunuma sprite
  komutu ve yüzey kontrolü dahildir. Doku maliyeti hazırlığın içinde
  ölçüldü. Tek başına doku aktarım süresi bu sonuçtan ayrıştırılamaz.
- Sürücü beklemeleri farklı çağrılara yansıyabilir. Karşılaştırmada
  toplam süreyi kullan. SDL VSync 1 ek kontrolünde de sıralama korundu.

## Davranış

[Ölçüm programı](../tests/benchmark.c) her turda ilk görevi 35° ve
10 m/s ile başlatır. 100 adet 20 ms adımın 11'incisinde atış başlar.
Prototip doğrudan fırlatıp 20 ms ilerler. Motorlu hedef boşluk olayını
işleyip iki 10 ms fizik adımı uygular. İlk görüntü ve 58 uçuş/sonuç
karesi çizilir. Girdi veya pencere olayıyla tetiklenen ek çizimler
senaryoya dahil edilmez. Her tur tek hedef dışı inişle bitti.

[Karşılaştırma betiği](../scripts/benchmark.py) her adımda durum, atış
sayısı, çizim kararı ve yatay konumu denetler. Konum toleransı
10⁻¹⁰ m. Eşleşmeyen sonuçta rapor üretimi durur. Gerçek oyunda prototip
değişken süre kullanır, motorlu uygulama 10 ms adımlarla ilerler.
Bu deney serbest kare aralıklarının tümünü kapsamaz.

## Tekrar çalıştırma

İki depoya erişimle [motor bağımlılıklarını](../README.md#mathot-ile-derleme)
hazırla. Linux'ta NVIDIA sürücüsüne ait ICD yolunu bilgisayara göre seç.
Test boyunca pencereleri yeniden boyutlandırma veya küçültme.

```sh
git submodule update --init -- external/mathot
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release -DYORUNGE_MATHOT=ON
cmake --build build-release --target bench_sdl bench_mathot
SDL_VIDEO_DRIVER=x11 VK_DRIVER_FILES=/usr/share/vulkan/icd.d/nvidia_icd.x86_64.json python3 scripts/benchmark.py build-release
```

Betik üç ayarın başlangıç sırasını döndürür. Her süreçte bir ısınma
turu atılır ve dört tur saklanır. Ham süreler nanosaniye cinsinden
derleme dizinindeki dokuz CSV dosyasına yazılır. Tekrar çalıştırma
önceki CSV dosyalarını yeniler. Ölçüm hedefleri normal derlemeye girmez.
