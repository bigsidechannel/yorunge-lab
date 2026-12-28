# Prototip modülleri

| Modül | Sorumluluk ve kaynak ömrü | Doğrulama |
|---|---|---|
| [Uygulama](main.c) | Pencereyi, çiziciyi ve dokuyu oluşturur. Klavyeyi oyun komutlarına çevirir. Çıkarken kaynakları bırakır. | Uygulamayı aç, ok tuşlarını dene ve Esc ile kapat. |
| [Oyun mantığı](game.h) | Çağıranın sahip olduğu Game içinde SI birimleriyle çalışır. Açı girdisi derecedir. SDL veya GPU gerektirmez. | [Mantık testleri](../tests/game_test.c) |
| [Görünüm](view.h) | Uygulamadan ödünç alınan çizici ve dokuya oyunun anlık durumunu çizer. Başarısızlığı çağırana iletir. | [Grafik testi](../README.md#grafik-testi) |

[Motorlu uygulama](engine_main.c) [display](display/README.md) ile Cairo sahnesini Vulkan penceresine sunar.
Uygulama [controls](controls/README.md) ile klavye/kumanda eylemlerini ve sabit adımları, [sound](sound/README.md) ile `mathot` ses efektlerini işler.
`--engine-version` sorgusu SDL başlatmadan sürümü okur.

Örnek akışta uygulama önce `game_start` ile durumu alır. Oyuncu boşluğa
bastığında `launch`, uçuş boyunca her karede `advance` çağrılır. Ardından
`view_draw` görüntüyü hazırlar ve uygulama kareyi sunar.
[Sayısal örnek ve durum geçişleri](../docs/OYUN.md) ayrı belgede açıklanır.
