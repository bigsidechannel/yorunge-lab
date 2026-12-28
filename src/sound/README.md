# sound · mathot tabanlı oyun sesi

[Uygulama](../engine_main.c) yalnız `YORUNGE_MATHOT=ON` iken bu katmanı kullanır.
`mathot` motorunun `MtVfs`, `MtResources` ve `MtAudio` bileşenleriyle `assets/audio/`
içindeki prosedürel WAV efektlerini (`launch.wav`, `hit.wav`, `block.wav`,
`miss.wav`, `star.wav`, `bounce.wav`, `well.wav`, `fanfare.wav`) oynatır.

- Canlı oyunda `MT_AUDIO_DEVICE` kipi kullanılır; aygıt yoksa oyun sessizce
  çalışmaya devam eder (`active = false`).
- `S` tuşu ile sessiz kip açılıp kapatılabilir.
- [Aygıtsız ses testi](../../tests/audio_test.c) `MT_AUDIO_OFFLINE` kipinde tüm
  efektlerin deterministik stereo PCM çıktısını ve sessiz kip davranışını doğrular.

```sh
ctest --test-dir build-engine -R engine.audio --output-on-failure
```
