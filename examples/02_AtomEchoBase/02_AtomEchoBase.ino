#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

bool ready;
void setup() {
  ready=speaker.begin() && voice.begin(speaker);
  if (!ready) return;
  M5.Display.println("Koyori");
  M5.Display.println("Press button");
  voice.setVolume(80);
}
void loop() {
  M5.update();
  if (ready && M5.BtnA.wasPressed() && !voice.isSpeaking())
    voice.sayAsync("このちいさなマイコンで、しゃべっています。");
  delay(10);
}
