#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (!speaker.begin() || !voice.begin(speaker)) return;
  voice.say("こんにちは、こよりです。");
}
void loop() { delay(10); }
