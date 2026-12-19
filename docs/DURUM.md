# Projeye dönüş

## Yeni oturumda nereden devam edilir?

19 Aralık 2026 itibarıyla aktif çalışma **mathot motorunda**. Bu makinede
`cd ~/Projects/mathot && codex` ile aç. Sonraki modele şu mesajı ver.

> mathot deposunda AGENTS.md ve docs/DURUM.md dosyalarını oku. Yerel Git durumunu ve GitHub'daki güncel işi doğrula. Sıradaki açık işten tek bir küçük adımla devam et. Testleri, belgeleri ve GitHub eşitlemesini tamamla.

[Motor devir belgesi](https://github.com/bigsidechannel/mathot/blob/main/docs/DURUM.md)
güncel işin kaynağıdır. Devir anında sırada **mathot #4** SDL3 penceresi var.
**yorunge-lab #4** GitHub Actions bakımıdır. İş numaralarını depo adıyla kullan.

## Yörünge Lab oyununa dönüldüğünde

[Oyun v0.1.0](https://github.com/bigsidechannel/yorunge-lab/tree/v0.1.0)
ile motor sürümleri bağımsızdır. Oyun için bu depoda AGENTS.md ve
docs/DURUM.md dosyalarını oku. Oyunun kodlaması duraklatıldı.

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
belgelendi. Motorun uygulama aşaması başladı. Güncel sürüm ve sonraki
motor işi için [mathot devir belgesini](https://github.com/bigsidechannel/mathot/blob/main/docs/DURUM.md)
kontrol et. Oyun henüz belirli bir motor sürümüne bağlanmadı.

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
