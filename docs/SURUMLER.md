# Yörünge Lab sürümleri

Sürüm kaynağı [CMakeLists.txt](../CMakeLists.txt) içindeki proje sürümüdür.
[Geçmiş](../CHANGELOG.md) değişimin gerekçesini içerir. İlk oynanabilir
prototip 0.1.0. Henüz kararlı dağıtım taahhüdü yoktur.

| Değişiklik | Örnek |
|---|---|
| Mevcut kurala uygun sonuç verecek hata düzeltmesi | 0.1.0 → 0.1.1 |
| Yeni görev, deney modu veya oyuncuya açık özellik | 0.1.0 → 0.2.0 |
| Kararlı kabul edilen ilk tam oyun | 1.0.0 |
| 1.0 sonrasında önceki kayıtları veya tanımlı veri biçimini bozan değişiklik | 1.2.0 → 2.0.0 |

0.x döneminde uyumsuz değişikliklerde orta sayıyı artır ve geçiş notu yaz.
Birden çok değişiklik varsa en yüksek artışı uygula. Yalnızca belge,
biçim veya iç düzenleme için oyun sürümünü artırma. Motorun sürümü bağımsızdır.
Entegrasyon başladığında kullanılan motor etiketini ve doğrulanan platformları
sürüm notlarına ekle.

## Sürüm çıkarma

1. Değişiklikleri CHANGELOG.md içinde Yayımlanmamış altında topla.
2. Doğrulanabilir bir kilometre taşında sürümü, tarihi, kapsamı ve bilinen
   sınırlamaları yaz. Sürüm kaynağını güncelle.
3. Aday etiketi kontrol et. Örneğin `python3 scripts/belge-kontrol.py v0.1.0`.
   Normal belge kontrolü için etiket parametresini çıkar.
4. Testler ve ilgili main commit'inin CI kontrolleri geçince aynı commit'e
   açıklamalı v etiketi koy. Yalnız o etiketi gönder ve uzak hedefi doğrula.
   Yayımlanmış etiketi taşıma. Yeni düzeltme için yeni sürüm oluştur.
