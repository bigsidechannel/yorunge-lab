# Yörünge Lab · 20 Aralık 2026

[Karar 014](KARARLAR.md#014) ile motor entegrasyonu başladı.
[Oyun v0.1.0](https://github.com/bigsidechannel/yorunge-lab/tree/v0.1.0)
ve motor sürümleri bağımsızdır. Üç görev, analitik uçuş, engeller ve
son 12 atışın grafiği korunur. [Açık tasarım soruları](TASLAK.md) duruyor.

## İlk bağlantı

[Oyun #5](https://github.com/bigsidechannel/yorunge-lab/issues/5)
mathot v0.5.0 alt modülünü sabitler. [Derleme](../README.md) için
motor seçeneğini aç. Oyun hâlâ SDL3, Cairo ve SDL_Renderer Vulkan
arka ucunu kullanır. Windows oyun testi yapılmadı.

Fedora 45 Debug prototip 1/1, motorlu derleme 2/2 geçti. Her iki hedef
offscreen llvmpipe ve X11 NVIDIA RTX 5070 Laptop ile üçer kare sundu.
Khronos doğrulamasında hata görülmedi. Bu test görsel eşitliği ölçmez.

## Sıradaki iş

[Oyun #6](https://github.com/bigsidechannel/yorunge-lab/issues/6)
için ok tekrarı ve tek fırlatmayı koruyarak sabit adımı sına.
Önce AGENTS.md ve `bash scripts/durum.sh` ile güncel durumu doğrula.
[Motor devri](https://github.com/bigsidechannel/mathot/blob/main/docs/DURUM.md)
ayrı depoda tutulur. İş numaralarını depo adıyla kullan.
