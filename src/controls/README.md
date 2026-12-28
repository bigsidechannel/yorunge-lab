# controls · Tuşlar ve oyun saati

[Uygulama](../engine_main.c) yalnız `YORUNGE_MATHOT=ON` iken bu katmanı kullanır.
[Kurallar](../game.h) pencere veya motor başlığı içermez.
SDL3 tuş kodları ve oyun kumandası düğmeleri ile `mathot` girdi eşleyicisi (`mt_input_bind`, `mt_input_bind_gamepad`) gerekir.

```c
Controls c = {0};
Game g = game_start();
if (controls_init(&c, 0) == MT_SUCCESS &&
    controls_key(&c, SDLK_SPACE, false, 1000000) == MT_SUCCESS)
  controls_frame(&c, &g, 10000000, false);
mt_input_destroy(c.input);
```

Gerçek döngüde başlangıç ve kare zamanları SDL_GetTicksNS ile alınır.
SDL_EVENT_KEY_DOWN zamanını aynı nanosaniye ekseninde, olay sırasıyla ver.
Boşluk ve Enter aynı eylemdir. Otomatik tekrar yalnız oklarda kabul edilir.
Her kabul edilen olay aynı anda bir basma ve bırakma üretir. Böylece
işletim sisteminin ok tekrarı korunur. MtStep eylem başına sayıları
verdiği için işlem sırasını ayrıca saklarız. Aynı adımda önce fırlatılan
kapsül sonraki açı değişikliğinden etkilenmez. 256 olaylık kapasite
128 bekleyen basışa karşılık gelir. Kuyruk hatasında döngüden çıkılır.

Adım 10 ms, kare başına en çok 50 ms ilerleme vardır. Daha uzun gecikmenin
fazlası atılır. Küçültmede ve geri açılan ilk karede fizik saati ilerlemez.
Yeni basışlar duraklatılmışken yok sayılır. Başlatılmış eşleyici tüm
çıkış yollarında uygulama tarafından bırakılır.

[Senaryo testi](../../tests/controls_test.c) 4, 17, 33 ve 50 ms aralıklarıyla
20 tur oynatır. Her turda doğrudan kural çağrılarıyla görev, konum, sonuç
ve tüm geçmişi karşılaştırır. Kuyruk dolumu ve yeniden kullanımı, adım
sınırı, tekrar ve duraklama da sınanır.

```sh
ctest --test-dir build-engine -R engine.controls --output-on-failure
```
