# Yörünge Lab · 20 Aralık 2026

[Karar 014](KARARLAR.md#014) ile motor entegrasyonu başladı.
[Oyun v0.1.0](https://github.com/bigsidechannel/yorunge-lab/tree/v0.1.0)
ve motor sürümleri bağımsızdır. Üç görev, analitik uçuş, engeller ve
son 12 atışın grafiği korunur. [Açık tasarım soruları](TASLAK.md) duruyor.

## İlk bağlantı

[Oyun #5](https://github.com/bigsidechannel/yorunge-lab/issues/5)
mathot v0.5.0 alt modülünü sabitler. [Derleme](../README.md) için
motor seçeneğini aç. İlk bağlantıda oyun SDL3, Cairo ve SDL_Renderer Vulkan
arka ucunu kullandı. Bu aşamada Windows testi yapılmadı.

Fedora 45 Debug prototip 1/1, motorlu derleme 2/2 geçti. Her iki hedef
offscreen llvmpipe ve X11 NVIDIA RTX 5070 Laptop ile üçer kare sundu.
Khronos doğrulamasında hata görülmedi. Bu test görsel eşitliği ölçmez.

## Girdi ve sabit zaman

[Oyun #6](https://github.com/bigsidechannel/yorunge-lab/issues/6)
ile [kontroller](../src/controls/README.md) motorlu hedefe taşındı.
Fedora 45 GCC Debug ve Clang ASan/UBSan motorlu testleri 3/3 geçti.
Dört kare aralığında 20 tur aynı sonuçları verdi. İki sunum yolu tekrar
sınandı. CI bağımsız prototipi ve alt modül referansını kontrol ediyor.

## Pencere ve çizim

[Oyun #7](https://github.com/bigsidechannel/yorunge-lab/issues/7)
için [mathot sunumu](../src/display/README.md) eklendi. Fedora 45 X11
üzerinde llvmpipe ve RTX 5070 Laptop ile Debug ve Release 4/4 geçti.
İki sürücüde üç kare, boyut değişimi, küçültme ve dönüş doğrulandı.
NVIDIA açılış görüntüsünde prototiple farklı piksel sayısı sıfır.

[Windows 10 x64 doğrulamasında](IHTIYACLAR.md) Release ile dört
kontrol ve üç kare iki kez geçti. Sanal makinede yazılımsal Vulkan
sürücüsü llvmpipe kullanıldı. Windows fiziksel GPU performansı ölçülmedi.

## Ses ve performans

#7 kapandı. [Oyun #8](https://github.com/bigsidechannel/yorunge-lab/issues/8)
kapsamında [aygıtsız ses testi](../README.md#aygıtsız-ses-testi) eklendi.
Fedora 45 GCC Debug ve Release ile ekran olmadan ses testi geçti.
X11 llvmpipe ve RTX 5070 Laptop üzerinde iki profilde de 5/5 ve üç
karelik sunum geçti. Windows ses testi yapılmadı. Oyun sessiz kalır.

[Performans karşılaştırmasında](PERFORMANS.md) aynı RTX 5070 Laptop
üzerinde 708 kare ve 492 bekleme adımı ayrı sayıldı. Ölçülen medyan
süre prototipte 11,889 ms, mathot ile 6,953 ms oldu. Atışlar eşleşti.

## Sıradaki iş

Oyun #5–#8 kapalı. [Motor #19 değerlendirmesi](https://github.com/bigsidechannel/mathot/blob/af2be0d/docs/YOL_HARITASI.md#uyum)
ile v0.5.0 sabit kaldı. Oyun sürümü 0.1.0. Alt modül güncellemesi yok.
Sıradaki onaylı çalışma motor deposundaki [#20](https://github.com/bigsidechannel/mathot/issues/20)
için önceki kilometre taşının kapanışını doğrulayıp 2D çizgi örneğini
piksel denetimiyle sınamak. Oyun #1–#4 ayrı önerilerdir.
Önce AGENTS.md ve `bash scripts/durum.sh` ile güncel durumu doğrula.
[Motor devri](https://github.com/bigsidechannel/mathot/blob/main/docs/DURUM.md)
ayrı depoda tutulur. İş numaralarını depo adıyla kullan.
