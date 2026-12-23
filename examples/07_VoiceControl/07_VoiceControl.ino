#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (!speaker.begin() || !voice.begin(speaker)) return;
  voice.setVolume(65);
  voice.setSpeed(0.85f);
  voice.setPitch(1.1f);
  voice.say("こんにちは、こよりです。");
  voice.setSpeed(1.2f);
  voice.setPitch(0.9f);
  voice.say(String("ただいま、")+String(25.3f,1)+"どです。");
}
void loop() { delay(10); }
