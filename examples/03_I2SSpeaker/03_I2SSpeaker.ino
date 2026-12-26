#include <KoyoriNano.h>
#include <KoyoriNanoI2S.h>

KoyoriNanoI2S speaker;
KoyoriNano voice;
void setup() {
  // MAX98357A BCLK, LRC, DIN. Adjust for your ESP32-C3, ESP32-S3 or ESP32-P4 board.
  if (!speaker.begin(4,5,6) || !voice.begin(speaker)) return;
  voice.setVolume(15);
  voice.say("こんにちは、こよりです。");
}
void loop() { delay(10); }
