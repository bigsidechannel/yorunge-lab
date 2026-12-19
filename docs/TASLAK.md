# Yörünge Lab · Karar soruları

**Aşama** — Tasarım görüşmesi. Oyun geliştirmeye başlama kararı bekleniyor.
Yürürlükteki çalışma kuralları [AGENTS.md](../AGENTS.md) içinde.
Mevcut prototipin davranışı [KARARLAR.md](KARARLAR.md) içinde anlatılır.

## Nasıl ilerleyeceğiz?

Her turda birbiriyle ilişkili birkaç soru seç. Kullanıcı kısa yanıt verebilir,
örneğin “M1 Linux, M2 karşılaştıralım, G1 ayrı dal”. Yanıt gelmeyen karar
açık kalır. Kesinleşen cevabı gerekçesiyle karar kaydına ekle ve ilgili
sorunun yanına bağlantı koy. Çelişki varsa önce kullanıcıya sor.

## İlk tur · Hedef ve çalışma biçimi

- **M1** [Linux ve Windows seçildi](KARARLAR.md#004). Okul bilgisayarında Vulkan, sürücü kurulumu ve internet erişimi var mı?
- **M2** Karşılaştırma aşağıda, seçim açık. SDL3 pencereyi ve girdiyi yönetecek. Çizimde SDL3’ün Vulkan arka ucu yeterli mi, yoksa Vulkan aygıtını, komutlarını ve shader'ları doğrudan C kodundan mı yönetmek istiyorsun?
- **G1** Test edilen küçük değişiklikler doğrudan main'e mi gönderilsin, yoksa iş başına ayrı dal açılıp birleştirmeyi sen mi yapacaksın?

## İkinci tur · Öğrenme ve oyun kuralları

- **O1** Öğretmenin değerlendirme ölçütleri, teslim tarihi ve sunum süresi nedir?
- **O2** Üç konudan hangisi ana hedef olsun? Oyuncu oyun sonunda hangi matematiksel sonucu kendi cümlesiyle açıklayabilmeli?
- **O3** Kapsül ve parabol fikrini koruyalım mı? Serbest deney, görevler veya ikisi birlikte mi olsun?
- **O4** Atıştan önce denklem, menzil ve tam eğriden hangileri görünsün? Oyuncu önce tahmin yapsın mı?
- **O5** Başarıyı hedef aralığı, sınırlı deneme, açıklama veya başka bir koşul mu belirlesin? Çarpışma deney verisine nasıl katılsın?
- **O6** Hız ve açı dışında hangi değişkenleri inceleyeceğiz? Sonuç tablosu, grafik, CSV veya sunum raporu gerekli mi?

## Üçüncü tur · Mimari sınırlar

- **M3** Tek uygulama mı geliştirelim, yoksa başka oyunlara taşınacak ortak bir katman istiyor musun?
- **M4** Fizik, deney verisi, sahne yönetimi, çizim ve girdi hangi modüllerde olsun? Modüller birbirine hangi verileri iletebilsin?
- **M5** Cairo gibi ek bağımlılıklar kabul ediliyor mu? Çevrimdışı derleme veya tek klasörle taşınabilir dağıtım gerekiyor mu?
- **M6** Görevler kod içinde mi, düzenlenebilir dosyalarda mı olsun? Sürüm değiştiğinde eski kayıtlar korunacak mı?
- **M7** C kodunda isimlendirme, bellek sahipliği, hata dönüşleri ve günlükleme için hangi kuralları istiyorsun?
- **M8** En düşük hedef donanım, pencere boyutu, kare hızı ve kabul edilebilir yükleme süresi ne olsun?

## Dördüncü tur · Görsel yön, ses ve teslim

- **V1** 2B, 2.5B veya 3B mi? Teknik bir laboratuvar, uzay macerası ya da başka bir görsel dil mi istiyorsun?
- **V2** Klavye, fare ve oyun kumandasından hangileri gerekli? Yazı ölçeği, renk körlüğü ve azaltılmış hareket ayarlarına ihtiyaç var mı?
- **V3** Ses efektleri, müzik ve anlatım olacak mı? Sesler kapalıyken geri bildirim nasıl verilsin?
- **V4** Hangi varlıkları kendin sağlamak istiyorsun? Üretim, lisans, kaynak gösterimi ve dosya boyutu için sınırların neler?
- **G2** Bir adımı tamamlanmış saymak için hangi testler, ekran görüntüleri ve kullanıcı incelemeleri gerekli?
- **G3** İlk uygulama adımı hangi tek çıktıyı üretmeli? Tasarım aşamasından uygulamaya ne zaman geçelim?

## M2 karşılaştırması

İki seçenekte de C23 ve SDL3 pencere yönetimi korunabilir. Henüz seçim yapılmadı.

| Konu | SDL3 Vulkan arka ucu | Doğrudan Vulkan |
|---|---|---|
| Bugünkü kod | Cairo sahneyi CPU'da çizer. SDL dokuyu Vulkan üzerinden sunar. | SDL pencere ve girdi sağlar. Uygulama Vulkan kaynaklarının ömrünü yönetir. |
| Kontrol | Hazır 2B çizim ve doku işlemleri | Shader, çizim hattı, bellek ve eşzamanlama uygulamaya aittir. |
| Linux ve Windows | Mevcut yapıyı iki ortamda paketleyip sınamak gerekir. | Ek olarak yüzey, sunum zinciri, yeniden boyutlandırma ve aygıt seçimi iki sistemde sınanır. |
| Eğitim hedefi | Matematik deneyine ve arayüze erken odaklanılabilir. | Vulkan programlamayı öğrenmek için daha çok alan açılır. |
| Performans | Tam ekran doku aktarımının maliyeti ölçülebilir. | Cairo aynı kalırsa aynı aktarım maliyeti sürebilir. Hızlanma garanti değildir. |

Öneri olarak matematik sunumu öncelikliyse önce mevcut yolu koruyabiliriz.
Vulkan öğrenmek de başlı başına hedefse ilk bağımsız deneme, SDL penceresinde
doğrudan Vulkan ile tek renk sunmak ve yeniden boyutlandırmayı sınamak olabilir.
Her iki yol da kullanıcı kararını bekliyor.
