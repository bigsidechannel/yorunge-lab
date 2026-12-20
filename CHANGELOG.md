# Yörünge Lab sürüm geçmişi

## Yayımlanmamış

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
