# Yörünge Lab belge rehberi

| Aradığım bilgi | Kaynak |
|---|---|
| Nasıl oynanır ve derlenir? | [Başlangıç](../README.md) |
| Nerede kaldık? | [Güncel durum](DURUM.md) |
| Hangi modül neyi yönetir? | [Kaynak dizini](../src/README.md) |
| İki sunum yolu nasıl karşılaştırılır? | [Performans](PERFORMANS.md) |
| Aygıtsız ses nasıl sınanır? | [Ses testi](../README.md#aygıtsız-ses-testi) |
| Motorlu pencere ve GPU testi nasıl çalışır? | [display](../src/display/README.md) |
| Motorlu zaman ve girdi nasıl çalışır? | [controls](../src/controls/README.md) |
| Motorlu oyun sesi nasıl çalışır? | [sound](../src/sound/README.md) |
| Atış nasıl hesaplanıyor? | [Oyun akışı ve veri modeli](OYUN.md) |
| Ne kararlaştırıldı? | [Kararlar](KARARLAR.md) |
| Hangi sorular açık? | [Tasarım görüşmesi](TASLAK.md) |
| Hangi sürümde ne değişti? | [Sürüm geçmişi](../CHANGELOG.md) ve [numaralandırma](SURUMLER.md) |
| Hangi hata nasıl önlenir? | [Dersler](DERSLER.md) ve [GitHub kayıtları](https://github.com/bigsidechannel/yorunge-lab/issues) |
| Eksik kaynak veya çevrimdışı iş var mı? | [İhtiyaçlar](IHTIYACLAR.md) ve [bekleyenler](BEKLEYEN.md) |
| Motorun arayüzü nasıl tasarlanıyor? | [mathot belgeleri](https://github.com/bigsidechannel/mathot/tree/main/docs) |

## Belge yazma kuralı

Her bilgi için bir ana belge seç, diğer sayfalardan ona bağlantı ver.
Tasarlanan davranışı çalışan özelliklerden ayır. Yeni modülde sorumluluğu,
girdiyi, çıktıyı, birimleri, verinin sahibini ve hata durumlarını açıkla.
Kural değiştiğinde aynı commit içinde ilgili örneği ve testi güncelle.
Kullanılan birimi veya varsayımı koddan okumak zorsa bildirim yanında açıkla.
