# Tasarım kararları

001–003 mevcut prototipi tanımlar. Gelecekteki mimari ve oyun kuralları
için kullanıcı onayı [tasarım görüşmesinde](TASLAK.md) alınacak.

## 001 · Öğrenme hedefi

Oyuncu bir kapsülü hedefe indirirken üç konuyu birlikte inceler.
Açı ve hızın parabole etkisi nicelikler ve değişimleri, engel doğru parçası
ile hedef aralığı geometriyi, tekrar edilen atışların hata dağılımı
istatistiksel araştırma sürecini temsil eder. Karşılaştırmada tek değişkeni
değiştirmek için hız sabit tutulabilir.

## 002 · Uçuş modeli

Kapsül nokta kabul edilir. Uçuşun sonu analitik hesaplanır, böylece kare
hızı değişse de kapsül engelin üzerinden atlamaz. Hata yatay uzaklıktır.
Çarpışmalar ayrı renkle gösterilir, ortalamaya dahildir. Denklem ve
varsayımlar [README](../README.md#matematik-deneyi) içinde tutulur.

## 003 · Uygulama sınırları

C23 oyun mantığı grafik ortamı olmadan test edilebilir. SDL3 pencereyi,
girdileri ve Vulkan sunumunu yönetir. Cairo, Türkçe metinleri ve grafikleri
SDL dokusuna çizer. Doğrudan Vulkan komut tamponları kullanılmıyor.
Bu ayrım, görsel değişikliklerin deney sonuçlarını etkilemesini önler.

Yeni bir karar alınırsa sıradaki numarayla gerekçeyi ve etkisini ekle.
Eski karar değiştiğinde onu değiştiren kararın numarasını belirt.

<a id="004"></a>
## 004 · Linux ve Windows

Kullanıcı M1 için her iki sistemi seçti. Mimari ve bağımlılıklar iki
platformda da çalışacak şekilde değerlendirilecek. Mevcut Linux testleri
Windows uyumluluğunu kanıtlamaz. Windows derleme ve grafik testi ayrıca
yapılacak. Okul bilgisayarının sürücü ve kurulum koşulları henüz bilinmiyor.

<a id="005"></a>
## 005 · Git sorumluluğu

Kullanıcı G1 için Git işlemlerini modele devretti. Tamamlanan değişiklikleri
test edip main'e gönder. İş dalı isteğe bağlıdır. Açılırsa testi, güvenli
birleştirmeyi ve son doğrulamayı model yürütür. Rutin Git adımları için
kullanıcıya iş bırakma. Çözülemeyen engelleri ve gerekli kararları bildir.

<a id="006"></a>
## 006 · Doğrudan Vulkan ve SDL3

M2 kararıyla hedef motor C23 kullanacak. SDL3 pencere, olay ve girdi
işlerini üstlenecek. Vulkan aygıtını, sunum zincirini, komutları ve GPU
kaynaklarının ömrünü motor yönetecek. Shader dili GLSL olacak. Amaç grafik
programlamayı öğrenmek ve çizim üzerinde denetim kazanmak. Ek geliştirme
süresi kabul edildi. Performans kazanımı ölçülmeden varsayılmayacak.

003 çalışan prototipi anlatmaya devam eder. SDL_Renderer ve Cairo kullanan
mevcut çizim yolu henüz değiştirilmedi. Cairo'nun yeni yapıdaki rolü açık.

<a id="007"></a>
## 007 · Yeniden kullanılabilir küçük oyun motoru

M3 hedefi, Yörünge Lab dışında başka oyunlara da hizmet edebilecek küçük
bir motor geliştirmek. Tek bir teslim tarihine göre kapsamı sıkıştırmadan
küçük, doğrulanabilir adımlarla ilerleyeceğiz. Motorun modül sınırları,
boyut desteği ve uygulamaya başlama zamanı için karar bekleniyor.

<a id="008"></a>
## 008 · mathot ve ilk sürümün kapsamı

Motorun adı **mathot**, ilk oyunun adı **Yörünge Lab**. Önce 2D çizimi
geliştireceğiz. Pencere, girdi ve kaynak yönetimini 2D çizimden ayrı
tutacağız. Böylece ileride 3D çizim eklemek için bu sistemleri yeniden
yazmak gerekmeyecek. İlk sürümde 3D desteği planlanmıyor.

<a id="009"></a>
## 009 · Bağımlılık politikası

Temel motor sistemlerini C23 ile kendimiz yazacağız. SDL3 ve Vulkan
üzerindeki altyapı bize ait olacak. Görüntü çözme, yazı tipi işleme ve
ses dosyası okuma gibi yardımcı işler için kütüphane kullanılabilir.
Seçim sırasında lisansı, Linux ve Windows desteğini ve derleme maliyetini
değerlendireceğiz. Bu karar belirli bir ek kütüphaneyi zorunlu kılmıyor.

<a id="010"></a>
## 010 · Ayrı depolar, statik kütüphane ve editör

[mathot](https://github.com/bigsidechannel/mathot) bağımsız motor deposudur.
Yörünge Lab oyununun kodu ve varlıkları bu depoda kalır. Motorun ilk
çıktısı statik kütüphane olacak. Oyun ileride bu kütüphaneye bağlanacak.
Motorun nasıl dağıtılacağı ve sürümünün nasıl sabitleneceği henüz açık.
Görsel editör motorun temel sistemlerinden sonra geliştirilecek.
