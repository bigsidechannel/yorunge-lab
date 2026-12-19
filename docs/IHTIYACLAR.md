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

## Windows pencere testi · doğrulandı

[Oyun #7](https://github.com/bigsidechannel/yorunge-lab/issues/7)
için 20 Aralık 2026 tarihinde Windows 10 x64 10.0.19044.7846 sanal
masaüstünde iki tur tamamlandı. Linux üzerinde LLVM-MinGW 20261215
(Clang 23.1.8) ile Windows UCRT64 Release hedefi derlendi. Çalıştırma
Windows üzerinde yapıldı. Oyun CI'ı yalnız bağımsız prototipi ve alt
modül referansını denetler.

- [Derleme](../README.md#motorlu-pencere-testi) için alt modül
  `external/mathot` v0.5.0, SDL3 3.4.22 (zlib), Cairo 1.18.6 (LGPL/MPL),
  Vulkan başlıkları ve yükleyicisi 1.4.370, glslc ve VMA 3.5.0 (MIT) kullanıldı.
  CMake yapılandırmasında iki YORUNGE seçeneği de açık olmalı.
- Test dizininde dört exe ve çalışma zamanı DLL'leri bulunmalı.
  Yazılım sürücüsü için MSYS2 UCRT64 Mesa 26.3.2 paketinden
  `vulkan_lvp.dll` ve bağımlılıklarını kullan. `VK_DRIVER_FILES` değerini
  bu DLL'ye işaret eden ICD JSON dosyasının tam yoluna ayarla.
  `VK_LOADER_DEBUG=driver` ile seçimi kaydet. İkili dosyalar yerelde kalır.
- [Windows betiği](../scripts/windows-test.cmd) oyun mantığı, kontroller,
  motor sürümü, GPU görüntüsü ve üç karelik çalıştırmayı sırayla sınar.
  İki turda da `mathot 0.5.0` ve `PASS` görüldü. İkinci turda Vulkan
  yükleyicisi hem pencere testi hem oyun için llvmpipe (LLVM 23.1.7,
  256 bit) bildirdi. 1200 × 760 görüntü karşılaştırması, 1000 × 380 ve
  600 × 700 boyutları, küçültme ve dönüş geçti. Fiziksel GPU sınanmadı.
