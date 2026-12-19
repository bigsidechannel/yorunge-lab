# Projeye dönüş

**Çalışan sürüm** — Üç görev, açı ve hız kontrolü, parabol önizlemesi,
engel çarpışması ve son 12 atışın grafiği var. Kayıtlar görevler arasında
taşınmıyor. Oynanabilir sürümün ilk commit'i `e8890e4`.

**Hedef platformlar** — Linux ve Windows. Linux test edildi. Windows derlemesi ve pencere testi henüz doğrulanmadı.

**Aşama** — Mimari ve oyun kurallarını kullanıcı belirliyor. Oyun
geliştirme duraklatıldı. Açık GitHub önerileri uygulama talimatı değildir.

**Hedef mimari** — [mathot](KARARLAR.md#008) önce 2D olacak ve ileride
3D’ye genişleyebilecek. [Doğrudan Vulkan, SDL3 ve GLSL](KARARLAR.md#006)
kullanılacak. [Temel sistemleri kendimiz yazacağız](KARARLAR.md#009).
Mevcut prototip hâlâ SDL_Renderer ve Cairo kullanıyor.

**Depolar** — [mathot](https://github.com/bigsidechannel/mathot) ayrı
bir depodur. [Statik kütüphane ve ileride editör](KARARLAR.md#010)
kararlaştırıldı. [Git alt modülü](KARARLAR.md#011) ile entegrasyon henüz yapılmadı. Bugünkü prototip tek başına derlenir.

[Girdi, zaman, sahne ve ayar kararları](KARARLAR.md#012) hedef mimariye aittir.

[Çizim ve kamera kararları](KARARLAR.md#013) tasarım aşamasındadır.

[Varlık ihtiyaçları](IHTIYACLAR.md) motorun ses ve dosya kararlarına bağlıdır.

[Motorun kalite planı](https://github.com/bigsidechannel/mathot/blob/main/docs/KALITE.md)
onaylandı. Bu plan henüz uygulanmamış motor kontrollerini de içeriyor.

[Motor mimarisi](https://github.com/bigsidechannel/mathot/blob/main/docs/MIMARI.md)
ve [geliştirme sırası](https://github.com/bigsidechannel/mathot/blob/main/docs/YOL_HARITASI.md)
belgelendi. Motor uygulamasına başlandı. [mathot #1](https://github.com/bigsidechannel/mathot/issues/1)
tamamlandı. [v0.1.0-dev.1](https://github.com/bigsidechannel/mathot/tree/v0.1.0-dev.1)
yalnızca sürüm bilgisi sunan statik çekirdektir. Motor tarafında sırada
[hata yönetimi ve günlükleme](https://github.com/bigsidechannel/mathot/issues/2)
var. Motorun kendi deposundaki güncel durumu kontrol et.

**Sıradaki adım** — Oyun tasarımında [öğrenme hedeflerini ve kuralları](TASLAK.md)
netleştir. Mevcut prototip motoru henüz kullanmıyor.

**Devir** — Yarım kod işi yok. [Dersleri](DERSLER.md) ve
[ihtiyaç kaydını](IHTIYACLAR.md) incele.

**Doğrulama** — Oynanabilir sürüm CTest, Mesa llvmpipe ve fiziksel NVIDIA
GPU ile üç karelik pencere testinden geçti. Yeni cihazda README'deki
komutlarla tekrar doğrula. Son CI sonucu için [Actions](https://github.com/bigsidechannel/yorunge-lab/actions)
sayfasına bak.

**Güncelleme** — Bu sayfa son durumu gösterir. İş tamamlandığında veya
yarım kaldığında ilgili paragrafı değiştir. Yarım iş için dal, ilgili issue,
son başarılı adım ve ilk yapılacak kontrolü yaz. Açık iş listesini buraya kopyalama.
