# Projeye dönüş

**Çalışan sürüm** — Üç görev, açı ve hız kontrolü, parabol önizlemesi,
engel çarpışması ve son 12 atışın grafiği var. Kayıtlar görevler arasında
taşınmıyor. Oynanabilir sürümün ilk commit'i `e8890e4`.

**Hedef platformlar** — Linux ve Windows. Linux test edildi. Windows derlemesi ve pencere testi henüz doğrulanmadı.

**Aşama** — Mimari ve oyun kurallarını kullanıcı belirliyor. Oyun
geliştirme duraklatıldı. Açık GitHub önerileri uygulama talimatı değildir.

**Hedef mimari** — [Doğrudan Vulkan, SDL3 ve GLSL](KARARLAR.md#006)
ile [küçük bir oyun motoru](KARARLAR.md#007). Prototip hâlâ SDL_Renderer
ve Cairo kullanıyor.

**Sıradaki adım** — [Tasarım görüşmesinde](TASLAK.md) V1 için ilk
görsel kapsamı ve M4 için motor ile oyun arasındaki sınırı netleştir.
Sonra öğrenme hedefleri ve oyun kurallarına geç.

**Devir** — Yarım kod işi yok. [Dersleri](DERSLER.md) ve
[ihtiyaç kaydını](IHTIYACLAR.md) incele.

**Doğrulama** — Oynanabilir sürüm CTest, Mesa llvmpipe ve fiziksel NVIDIA
GPU ile üç karelik pencere testinden geçti. Yeni cihazda README'deki
komutlarla tekrar doğrula. Son CI sonucu için [Actions](https://github.com/bigsidechannel/yorunge-lab/actions)
sayfasına bak.

**Güncelleme** — Bu sayfa son durumu gösterir. İş tamamlandığında veya
yarım kaldığında ilgili paragrafı değiştir. Yarım iş için dal, ilgili issue,
son başarılı adım ve ilk yapılacak kontrolü yaz. Açık iş listesini buraya kopyalama.
