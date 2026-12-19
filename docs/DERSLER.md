# Hatalardan öğrenme

Hata takibi GitHub Issues üzerinde yapılır. Bu belge sonraki çalışmada
uygulanabilecek, kanıta dayalı önlemleri saklar. Aynı neden tekrarlandığında
mevcut dersi güncelle. Doğrulanmamış nedenleri issue içinde hipotez olarak tut.

## D01 · Erişimi işlemin çalışacağı ortamda sına

**Belirti** — GitHub bağlantısı depoyu okurken terminalde DNS çözümlemesi
başarısız oldu. Yapılandırma dosyasında ağ açık görünüyordu.

**Kanıt** — Aynı oturumda onaylı terminal komutları API'den HTTP 200 aldı
ve uzak main dalını okuyabildi. Etkin izinler komut ortamına göre farklıydı.

**Önlem** — GitHub bağlantısı, terminal ağı ve yerel Git yazma iznini ayrı
kontrol et. Yapılandırma metninden erişim sonucu çıkarma. Uzak commit'i
okumadan senkronizasyonu tamamlandı diye bildirme.

## D02 · Grafik testinin kullandığı aygıtı kaydet

**Belirti** — Sanal ekran testi geçerken masaüstünde pencere açılamadı.

**Kanıt** — Sanal test llvmpipe, izinli masaüstü testi fiziksel NVIDIA
aygıtını raporladı. İki test farklı çalışma ortamlarını doğruluyor.

**Önlem** — Grafik hatalarında SDL video sürücüsünü, Vulkan aygıtını ve
test türünü kaydet. Üç karelik test görsel doğruluğu veya tüm kontrollerin
çalıştığını kanıtlamaz. İlgili sahneyi ayrıca gözden geçir.

## Yeni ders şablonu

- Kimlik, başlık ve ilgili issue veya commit bağlantısı
- Belirti ve en kısa tekrar adımı
- Doğrulanmış neden ve kanıt
- Düzeltme ve tekrarını önleyecek kontrol
- Regresyon testi veya elle doğrulama adımı ve sonucu

## D03 · Derleyici önbelleğinin yazma iznini kontrol et

Başlık değişince Ninja derlemeyi başlattı fakat ccache kullanıcının
önbellek dizininde geçici dosya oluşturamadı. Aynı derleme izinli ortamda
ve ardından CTest başarıyla tamamlandı. Bu hatada önce ccache yolunu ve
yazma yetkisini doğrula. Kaynak değişikliği yapmadan derlemeyi tekrar sına.
