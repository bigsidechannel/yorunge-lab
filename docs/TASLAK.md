# Yörünge Lab · Karar soruları

**Aşama** — Tasarım görüşmesi. Oyun geliştirmeye başlama kararı bekleniyor.
Yürürlükteki çalışma kuralları [AGENTS.md](../AGENTS.md) içinde.
Mevcut prototipin davranışı [KARARLAR.md](KARARLAR.md) içinde anlatılır.

## Nasıl ilerleyeceğiz?

Her turda birbiriyle ilişkili birkaç soru seç. Kullanıcı kısa yanıt verebilir,
örneğin “O3 iki mod, V1 2B”. Yanıt gelmeyen karar
açık kalır. Kesinleşen cevabı gerekçesiyle karar kaydına ekle ve ilgili
sorunun yanına bağlantı koy. Çelişki varsa önce kullanıcıya sor.

## İlk tur · Hedef ve çalışma biçimi

- **M1** [Linux ve Windows seçildi](KARARLAR.md#004). Okul bilgisayarında Vulkan, sürücü kurulumu ve internet erişimi var mı?
- **M2** [SDL3 pencere ve girdi, doğrudan Vulkan çizimi ve GLSL seçildi](KARARLAR.md#006).
- **G1** [Test edilmiş işler main’e gider, iş dallarını model birleştirir](KARARLAR.md#005).

## İkinci tur · Öğrenme ve oyun kuralları

- **O1** Teslim tarihi şu an planı sınırlamıyor. Öğretmenin değerlendirme ölçütleri ve sunum süresi nedir?
- **O2** Üç konudan hangisi ana hedef olsun? Oyuncu oyun sonunda hangi matematiksel sonucu kendi cümlesiyle açıklayabilmeli?
- **O3** Kapsül ve parabol fikrini koruyalım mı? Serbest deney, görevler veya ikisi birlikte mi olsun?
- **O4** Atıştan önce denklem, menzil ve tam eğriden hangileri görünsün? Oyuncu önce tahmin yapsın mı?
- **O5** Başarıyı hedef aralığı, sınırlı deneme, açıklama veya başka bir koşul mu belirlesin? Çarpışma deney verisine nasıl katılsın?
- **O6** Hız ve açı dışında hangi değişkenleri inceleyeceğiz? Sonuç tablosu, grafik, CSV veya sunum raporu gerekli mi?

## Üçüncü tur · Mimari sınırlar

- **M3** [Başka oyunlarda da kullanılabilecek küçük bir motor hedeflendi](KARARLAR.md#007).
- **M4** Fizik, deney verisi, sahne yönetimi, çizim ve girdi hangi modüllerde olsun? Modüller birbirine hangi verileri iletebilsin?
- **M5** [Yardımcı kütüphane politikası seçildi](KARARLAR.md#009). Çevrimdışı derleme veya tek klasörle taşınabilir dağıtım gerekiyor mu?
- **M6** Görevler kod içinde mi, düzenlenebilir dosyalarda mı olsun? Sürüm değiştiğinde eski kayıtlar korunacak mı?
- **M7** C kodunda isimlendirme, bellek sahipliği, hata dönüşleri ve günlükleme için hangi kuralları istiyorsun?
- **M8** En düşük hedef donanım, pencere boyutu, kare hızı ve kabul edilebilir yükleme süresi ne olsun?

## Dördüncü tur · Görsel yön, ses ve teslim

- **V1** [mathot önce 2D ile başlayacak](KARARLAR.md#008). Teknik bir laboratuvar, uzay macerası ya da başka bir görsel dil mi istiyorsun?
- **V2** Klavye, fare ve oyun kumandasından hangileri gerekli? Yazı ölçeği, renk körlüğü ve azaltılmış hareket ayarlarına ihtiyaç var mı?
- **V3** Ses efektleri, müzik ve anlatım olacak mı? Sesler kapalıyken geri bildirim nasıl verilsin?
- **V4** Hangi varlıkları kendin sağlamak istiyorsun? Üretim, lisans, kaynak gösterimi ve dosya boyutu için sınırların neler?
- **G2** Bir adımı tamamlanmış saymak için hangi testler, ekran görüntüleri ve kullanıcı incelemeleri gerekli?
- **G3** İlk uygulama adımı hangi tek çıktıyı üretmeli? Tasarım aşamasından uygulamaya ne zaman geçelim?

## M2 karşılaştırması

Karar verildi. Sol sütun çalışan prototipi, sağ sütun hedef mimariyi gösterir.

| Konu | SDL3 Vulkan arka ucu | Doğrudan Vulkan |
|---|---|---|
| Bugünkü kod | Cairo sahneyi CPU'da çizer. SDL dokuyu Vulkan üzerinden sunar. | SDL pencere ve girdi sağlar. Uygulama Vulkan kaynaklarının ömrünü yönetir. |
| Kontrol | Hazır 2B çizim ve doku işlemleri | Shader, çizim hattı, bellek ve eşzamanlama uygulamaya aittir. |
| Linux ve Windows | Mevcut yapıyı iki ortamda paketleyip sınamak gerekir. | Ek olarak yüzey, sunum zinciri, yeniden boyutlandırma ve aygıt seçimi iki sistemde sınanır. |
| Eğitim hedefi | Matematik deneyine ve arayüze erken odaklanılabilir. | Vulkan programlamayı öğrenmek için daha çok alan açılır. |
| Performans | Tam ekran doku aktarımının maliyeti ölçülebilir. | Cairo aynı kalırsa aynı aktarım maliyeti sürebilir. Hızlanma garanti değildir. |

## mathot için hedef dizin yapısı

Bu şema uygulamaya geçildiğinde izleyeceğimiz yönü gösterir. Çalışan
prototip şimdilik `src/` altında. Dizinler ihtiyaç çıktıkça açılacak.

| Hedef dizin | İçerik |
|---|---|
| `engine/core/` | Motorun başlatılması, kapatılması ve ortak hata yönetimi |
| `engine/platform/` | SDL3 penceresi ve işletim sistemi olayları |
| `engine/input/` | Aygıt olaylarından üretilen girdi durumu |
| `engine/renderer/` | Vulkan kaynakları ve ilk aşamada 2D çizim |
| `engine/math/` | Oyunlar arasında paylaşılabilen matematik işlemleri |
| `engine/audio/` | Ses oynatma |
| `engine/resources/` | Varlık yükleme ve kaynak ömrü |
| `games/yorunge-lab/` | Atış modeli, görevler, deney verileri ve oyunun arayüzü |
| `examples/` | Oyundan bağımsız motor örnekleri |
| `tests/`, `tools/`, `docs/` | Testler, geliştirme araçları ve belgeler |

## M4 için öneri · Motor ve oyun sınırı

Bu bölüm görüşme taslağıdır. Aşağıdaki ayrım henüz onaylanmadı.

| Bölüm | Sorumluluk | Örnek |
|---|---|---|
| Platform | SDL3 penceresi, zaman ve girdi olayları | Sağ ok tuşuna basıldı |
| Çizim | Vulkan kaynakları ve genel çizim işlemleri | Verilen noktaların arasına çizgi çiz |
| Yörünge Lab | Öğrenme kuralları, fizik ve istatistik | Açıyı değiştir, parabol noktalarını hesapla |
| Uygulama | Oyunun girdisini ve görsel çıktısını motora bağlama | Yeni noktaları çizime ilet |

**Sınırı nasıl sınarız?** Motoru başka bir uygulama kullandığında kapsül,
atış veya deney kayıtlarına ihtiyaç duymamalı. Oyun mantığı testleri de
pencere açmadan ve fiziksel GPU gerektirmeden çalışabilmeli.

**İlk küçük deneme önerisi** — Uygulamaya geçiş onaylandığında mevcut
oyunu koruyarak ayrı bir örnekte SDL3 penceresine doğrudan Vulkan ile tek
renk sun. Pencere boyutunu değiştir, küçültüp geri aç ve kapat. Doğrulama
katmanı hatalarını ve kullanılan aygıtı kaydet. Linux ve Windows sonuçlarını
ayrı raporla. Oyun aktarımına bu denemede başlama.
