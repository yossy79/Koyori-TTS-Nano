#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

void setup() {
  if (!speaker.begin() || !voice.begin(speaker)) return;
  for (auto text : {"{あめが:1}ふる。","{あめが:2}ふる。"}) {
    if (voice.prepare(text)) {
      M5.Display.println(voice.accent());
      voice.play();
      delay(500);
    }
  }
}
void loop() { delay(10); }
