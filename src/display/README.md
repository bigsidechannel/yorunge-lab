# mathot ile sunum

[Motorlu uygulama](../engine_main.c) ana iş parçacığında boş bir
`Display` ile `display_open` çağırır. Hata dahil her çıkışta
`display_close` sırasıyla dokuyu, çiziciyi, pencereyi ve tamponu bırakır.
SDL olaylarını yalnız uygulama tüketir. `display_event` piksel boyutunu
izler. Küçültme sırasında uygulama fizik ve sunumu durdurur.

`display_update` oyun değiştiğinde [Cairo sahnesini](../view.c) 1200 × 760
opak ARGB8888 olarak çizer. RGBA8 dönüşümünden sonra yeni motor dokusu
hazırsa önceki bırakılır. Yüzey değişince son doku yeniden kullanılır.
Her değişiklikte yeni doku oluşturmanın maliyeti henüz ölçülmedi.

`display_present` genişlik ve yükseklik oranlarının küçüğünü kamera
ölçeği yapar. Tek sprite ortada kalır. Atlanan karede veya sunum boyutu
olaydan farklıysa tekrar sunulur. Motor hatasında uygulama kapanır.

[GPU testi](../../tests/display_test.c) üç oyun durumunda SDL ile bağımsız
renk dönüşümü yapar. GPU çıktısında kanal başına en çok bir birim farka
izin verir. 1000 × 380 ve 600 × 700 pencerelerde düğmeyi ve boş kenarı,
küçültmede atlanan kareyi ve dönüşte aynı dokuyu denetler.
[Çalıştırma](../../README.md#motorlu-pencere-testi)
