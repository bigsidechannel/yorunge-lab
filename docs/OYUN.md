# Prototipin oyun akışı

[main.c](../src/main.c) SDL olaylarını işler. [game.c](../src/game.c)
kuralları uygular. [view.c](../src/view.c) güncel durumu okur ve çizer.
Kuralların testi [game_test.c](../tests/game_test.c) içinde çalışır.

[Motorlu uygulama](../src/engine_main.c) pencere ve Vulkan sunumunu [display](../src/display/README.md) ile yönetir.
Motorlu derlemede [controls](../src/controls/README.md) bu kuralları 10 ms adımlarla uygular.

## Bir atışın yaşamı

| Durum | Olay | Sonuç |
|---|---|---|
| AIM | Boşluk veya Enter | FLIGHT başlar |
| FLIGHT | Zaman ilerler | Engel, isabet veya ıskalama belirlenir. Tek kayıt eklenir. |
| BLOCKED veya MISS | Yeniden fırlat | Aynı değerlerle yeni atış |
| HIT | Boşluk veya Enter | Sonraki görev veya COMPLETE |
| HIT, BLOCKED veya MISS | Ok tuşu | Aynı görevde kayıtlar korunarak AIM |
| COMPLETE | Boşluk veya Enter | İlk görev, boş geçmiş |

Uçuş ve tamamlanma sırasında açıyı veya hızı değiştirmek etkisizdir.
[Game](../src/game.h) nesnesi her görevin son 12 denemesini kendi dizisinde
tutar. Görev değiştiğinde dizi sıfırlanır. Diskte kayıt yoktur.

## Elle kontrol örneği

İlk görevde açı 45°, hız 10 m/s, yerçekimi 10 m/s² olsun.
[Denklemden](../README.md#matematik-deneyi) y = x − 0,1x² çıkar.
Tepe noktası (5 m, 2,5 m), iniş 10 m'dir. Hedef merkezi 8 m olduğundan
yatay hata 2 m çıkar. Bu değer 0,5 m toleransı aşar ve sonuç MISS olur.

Engelli görevlerde uçuşun fiziksel menzili engelin ötesindeyse, engelin
x konumundaki yükseklik hesaplanır. Üst kenara değmek de çarpışmadır.
BLOCKED için hata, engelle hedef merkezi arasındaki yatay uzaklıktır.
