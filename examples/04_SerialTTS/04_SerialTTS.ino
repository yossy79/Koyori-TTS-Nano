#include <KoyoriNano.h>
#include <KoyoriNanoM5.h>

KoyoriNanoM5 speaker;
KoyoriNano voice;

bool ready, pending;
String line;
bool overflow;
void setup() {
  ready=speaker.begin() && voice.begin(speaker);
  Serial.begin(115200);
  if (!ready) return;
  M5.Display.println("Koyori");
  M5.Display.println("Voice terms:");
  M5.Display.println("See README");
}
void loop() {
  if (pending && !voice.isSpeaking()) {
    pending=false;
    if (voice.wait()) Serial.printf("DONE %s\n",voice.accent());
    else Serial.printf("ERR %s\n",voice.error());
  }
  while (Serial.available()) {
    char c=Serial.read();
    if (c=='\r') continue;
    if (c!='\n') {
      if (line.length()>=1024) overflow=true;
      else line+=c;
      continue;
    }
    if (overflow) Serial.println("ERR line too long");
    else if (line=="?") Serial.printf("READY %d BUSY %d PSRAM %u HEAP %u MIN %u\n",ready,voice.isSpeaking(),ESP.getPsramSize(),ESP.getFreeHeap(),ESP.getMinFreeHeap());
    else if (line=="!") voice.stop();
    else if (line=="TERMS") Serial.println("Koyori / Koyori Voice Terms 1.0 / https://huggingface.co/yossy79/Koyori-TTS-Large/blob/main/speakers/koyori/NOTICE.md");
    else if (!ready) Serial.println("ERR speaker");
    else if (pending || !voice.sayAsync(line)) Serial.println("BUSY");
    else { pending=true; Serial.println("START"); }
    line=""; overflow=false;
  }
  delay(1);
}
