# Dış kaynak ve araç ihtiyaçları

Şu anda tasarım görüşmesini engelleyen bir eksik yok. Görsel yön henüz
seçilmediği için belirli bir varlık paketi gerekmiyor.

## Motorla uyum

İçerik talep ederken [mathot varlık tasarımındaki](https://github.com/bigsidechannel/mathot/blob/main/docs/VARLIKLAR.md)
biçimleri esas al. İlk aşamada efektlerde WAV, müzikte FLAC veya MP3,
sprite ve arayüzde PNG, arka planlarda JPEG hedefleniyor. KTX2 ileride
değerlendirilecek. Prototipte bu yükleyiciler henüz yok.

Her varlık için oyun içi mantıksal yolu, kaynağı ve lisansı belirt.
Geliştirme klasörü ile dağıtım paketi aynı mantıksal yolu kullanacak.
Oyun içeriği bu depoya, genel yükleme ve paketleme araçları motor deposuna aittir.

## Bir ihtiyaç ortaya çıktığında

Önce depodaki kaynakları ve kullanılabilir araçları kontrol et. Erişim yoksa
kullanıcıya aynı turda haber ver. İhtiyaç kaydını burada aç ve ilgili GitHub
işine bağla. Bağımsız işleri sürdürebilirsin. Kullanıcıya ait kararları
geçici bir seçimle kesinleştirme.

## İstek şablonu

- **Kimlik ve durum** — İlgili görev, hangi adımın durduğu ve neden gerektiği.
- **Aranan içerik** — Sahnedeki kullanım, stil, kabul edilecek örnek ve kaçınılacak özellikler.
- **Teknik teslim** — Adet, biçim, boyut, dosya adı, hedef klasör ve varsa kaynak dosya.
- **Görsel için** — Piksel ölçüsü, şeffaflık, yön, merkez noktası, animasyon kareleri ve süre.
- **Ses için** — Süre, örnekleme hızı, kanal sayısı, döngü, ses karakteri ve sessiz çalışmadaki karşılığı.
- **Motor veya araç için** — İşletim sistemi, gerekli sürüm ve özellik, başarısız kontrol, kullanıcının yapacağı işlem ve doğrulama komutu.
- **Haklar** — Kaynak, lisans, atıf ve depoda paylaşma izni. Parola veya lisans anahtarı isteme.
- **Kabul** — Nasıl sınanacağı, varsa geçici alternatif ve onun için kullanıcı kararı.

Sadece ilgili alanları doldur. Bilinmeyen bir ayrıntıyı zorunlu şart gibi
yazma. Teslimden sonra gerçek dosya yolu, lisans ve kontrol sonucunu kaydet.

## Windows pencere testi · bekliyor

[Oyun #7](https://github.com/bigsidechannel/yorunge-lab/issues/7)
için yerel Windows masaüstü bu Linux ortamında bulunmuyor. Oyun CI'ı
özel motor deposunu derlemiyor. Wine sonucu Windows kanıtı sayılmaz.

- Hedef ortam lisanslı Windows 11 x64, %100 ölçek, Vulkan 1.3 destekli
  sürücü ve iki özel depoya okuma erişimi olan bir masaüstü.
- Örnek araç zinciri MSYS2 UCRT64, GCC C23 ve C++17, Ninja, CMake 3.25+,
  pkg-config, Cairo (LGPL/MPL), SDL3 3.4.22 (zlib), Vulkan SDK ve glslc
  (bileşenlerin kendi lisansları), VMA 3.5.0 (MIT). DejaVu Sans önerilir.
  Araçlar yerelde kalır. Lisans anahtarı veya ikili paket paylaşılmaz.
- Oyun kökünde [motorlu derlemeyi ve pencere testini](../README.md#motorlu-pencere-testi)
  çalıştır. Alt modül `external/mathot`, çıktı `build-engine/matematik.exe`.
  İşe commit, Windows sürümü, GPU ve sürücü, CTest sonucu, üç kare ve
  boyut değişimi, küçültme, geri dönüş gözlemlerini ekle.
