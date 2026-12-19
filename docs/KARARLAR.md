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
