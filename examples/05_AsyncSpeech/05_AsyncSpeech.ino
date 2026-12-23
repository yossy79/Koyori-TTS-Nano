#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (!speaker.begin() || !voice.begin(speaker)) return;
  voice.sayAsync("ボタンをおすと、よみあげをとめます。");
}
void loop() {
  M5.update();
  if (voice.isSpeaking() && M5.BtnA.wasPressed()) voice.stop();
  delay(10);
}
