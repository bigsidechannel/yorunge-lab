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
Sürüm sabitleme kararı için [011](#011) kaydına bak.
Görsel editör motorun temel sistemlerinden sonra geliştirilecek.

<a id="011"></a>
## 011 · Motor sürümünü sabitleme ve belge dili

010'daki açık soruyu Git alt modülüyle çözüyoruz. İlk derlenebilir mathot
sürümüyle entegrasyona geçildiğinde motorun test edilmiş bir etiketinin
işaret ettiği commit oyun deposunda sabitlenecek. Değişen main dalı otomatik
izlenmeyecek. Tasarım etiketi kütüphane içermediğinden prototipe eklenmedi.

Güncelleme sırasında eski ve yeni motor etiketiyle commit kimliklerini yaz,
oyunu yeniden derle, mantık ve grafik testlerini çalıştır. Özel motor deposuna
erişimi olan temiz bir ortamda alt modülün alınabildiğini de doğrula.
Uyumluluk doğrulanınca oyun deposundaki referansı ve sürüm notlarını güncelle.

Kod ve API adları İngilizce, açıklamalar ve teknik belgeler Türkçe olacak.
Her modül kendi README.md dosyasını taşıyacak. Dışarıya açık C bildirimleri
Doxygen biçiminde açıklanacak. Otomatik HTML üretimi sonraki aşamadır.

<a id="012"></a>
## 012 · mathot çalışma zamanı ile entegrasyon

[Motor tasarımında](https://github.com/bigsidechannel/mathot/blob/main/docs/TASLAK.md)
eylem eşleme, sabit fizik adımıyla bağımsız görüntü üretimi, sahne yönetimi
ve TOML ayar dosyaları onaylandı. Oyun, hangi eylemin atışı başlattığını
ve bir görev bittiğinde hangi sahneye geçileceğini belirleyecek.

Örneğin Boşluk ve Enter aynı fırlatma eylemine bağlanabilir. Fizik bir karede
birden fazla kez ilerlese bile tek basış yalnızca bir kez işlenmeli. Ayarlar
için TOML seçimi, görev ve deney verilerinin dosya biçimini belirlemiyor.

Mevcut prototip tuşları doğrudan işler ve değişken süreyle ilerler. Bu
tasarım kararı mevcut oyun davranışını veya sürümünü değiştirmedi.

<a id="013"></a>
## 013 · Çizim verilerinin ömrü ve kamera

[mathot grafik tasarımına](https://github.com/bigsidechannel/mathot/blob/main/docs/GRAFIK.md)
göre oyun, parabolün geçici noktalarını başarılı kuyruk çağrısından sonra
yeniden kullanabilir. Motor noktaları kopyalar ve çizimde kullanılan doku
kaynaklarını son kullanıma kadar korur.

Ortografik kamera taşınabilir, döndürülebilir ve yakınlaştırılabilir.
Örnek kontrol olarak aynı atışı farklı kamera konumlarında karşılaştır.
Hedef uzaklığı, yatay hata ve ekrana sabitlenen deney paneli değişmemeli.
Oyun arayüzü mathot ile çizilecek. Mevcut prototip hâlâ Cairo kullanıyor.

<a id="014"></a>
## 014 · Aşamalı motor geçişi

Kullanıcı 0.6.0 motor yol haritasını onayladı. 011 kapsamındaki ilk
sabit referans mathot v0.5.0, `0db8e70822369ec4ce4f0ad6610b79671d06ec6f`.
Oyun ve motor ayrı özel depolardır. Karşılaştırma için mevcut prototip
korunur. `YORUNGE_MATHOT=ON` ile uygulama statik hedefe bağlanır.
Sürüm kontrolü pencereden önce yapılabilir. Kurallar ve testleri
motordan bağımsız kalır. Sırayla girdi ve zaman, pencere ve çizim,
ses ve performans denenecek. Öğrenme ve oyun kuralları değişmedi.

<a id="015"></a>
## 015 · Sabit fizik saati

012 için ilk uygulamada saniyede 100 adım seçildi. Böylece prototipin
50 ms gecikme sınırı beş tam adıma denk gelir. Uzun duraklamadan
dönüşte uçuşun sıçramaması için küçültülen süre sayılmaz. Ok tekrarları
SDL'den gelir. Boşluk ve Enter tekrarları fırlatma üretmez. Karşılaştırma
yapabilmek için bağımsız prototip değişken zamanlı kalır.

<a id="016"></a>
## 016 · Tek pencere ve ortak sahne

Motorlu hedefte pencere ve Vulkan sunumu mathot v0.5.0'a ait.
İki hedef Türkçe metin ve parabolü aynı Cairo işleviyle üretir.
Böylece sunum farkı aynı oyun durumunda piksel düzeyinde sınanır.
Motorun pencere alıcısı ok tekrarlarını süzdüğü için SDL kuyruğunu
yalnız uygulama okur. Karar 015'teki tuş davranışı korunur.

<a id="017"></a>
## 017 · Ses deneyi

Yeni oyun sesi seçilmedi. Normal uygulama ses motoru başlatmaz.
Yalnızca test hedefi sabit motor alt modülündeki 440 Hz WAV örneğini
kullanır. Her 10 ms fizik adımına karşılık 48 kHz hızında 480 stereo
kare belleğe yazılır. Oynatım başlatma, durdurma ve kaynak bırakma
aynı uçuş içinde sınanır. Deney oyuna varlık veya aygıt zorunluluğu eklemez.

<a id="018"></a>
## 018 · Sunum ölçümü

İki çizim yolunu aynı Release derlemesinde ayrı test programlarıyla
ölçüyoruz. Sunum beklemeleri sürücüye göre farklı çağrılara yansıdığından
kare toplamına bakıyoruz. Oyuncunun normal döngüsünü değiştirmiyoruz.
[Senaryo, sınırlar ve sayısal sonuçlar](PERFORMANS.md) birlikte tutulur.

<a id="019"></a>
## 019 · mathot 1.0.0 ile uyumluluk

Kararlı C23 sürümü kullanıcı onayıyla ilk bağlantıdaki 0.5.0'ın yerini
aldı. Alt modül ve CI aynı commit'i, CMake ve sürüm testi aynı sürümü
denetler. Tek SDL olay okuyucusu ve oyun kuralları korunur. Normal
oyun davranışı değişmediği için oyun sürümü 0.1.0 kalır.
