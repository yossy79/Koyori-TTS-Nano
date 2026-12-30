# Koyori-TTS Nano 2.1.0

[日本語](README.md) · [Arduino examples](examples/) · [Benchmarks](TECHNICAL.md)

Offline Japanese speech synthesis for ESP32, ESP32-C3, ESP32-S3, ESP32-P4 and browsers. The synthetic voice is **Koyori**. Output is 24 kHz, mono, signed 16-bit PCM. Arduino accepts kana, letters, numbers and supported symbols. The browser also estimates kanji readings. Split long sentences at punctuation to stay within 64 phonemes including pauses.

## Try it

- Browser — Extract the browser ZIP and open [index.html](docs/index.html). Text and speech stay on the device.
- Arduino IDE — Install KoyoriNano-2.1.0.zip using Add .ZIP Library. For Atom S3R with Echo Base, install M5Unified and M5GFX (tested with 0.3.0 of each). Open [01_HelloKoyori](examples/01_HelloKoyori/01_HelloKoyori.ino). The ESP32 Arduino core was tested with 3.3.7.
- PlatformIO — Run `pio run -e atoms3r` to build the serial demo, `pio run -e tab5` for M5Stack Tab5 (ESP32-P4), or `pio run -e atomecho` for the original Atom Echo (Atom Voice). Send a line of UTF-8 text at 115200 baud. Send ! on its own line to stop playback.

Version 2.1 improves phoneme timing and pitch continuity while keeping the model size unchanged.

Measured on Atom S3R at 240 MHz with PSRAM disabled, the v2.0 engine generated speech at 2.58 times real time. This includes text processing and excludes speaker playback and serial transfer.

## Terms and migration

[Apache-2.0](LICENSE) covers original code. The [model license](LICENSE-model.md) and [Koyori voice terms](speakers/koyori/NOTICE.md) apply separately. See [licensing](LICENSING.md) and [third-party notices](THIRD_PARTY_NOTICES.md). The Japanese terms govern. Finished works can be monetized. Do not redistribute generated audio as reusable assets or provide the voice to others via models trained on generated speech. Include the required notices when redistributing the model and show the speaker and voice terms to users of devices or services.

The voice has changed. Pin the [previous revision](https://github.com/yossy79/Koyori-TTS-Nano/tree/8a4187460788a8895f49bb65d90e71ff48acf072) for the Tsukuyomi-chan model and its original terms.
