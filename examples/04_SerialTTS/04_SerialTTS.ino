// For the original Atom Echo (Atom Voice), uncomment the next line.
// #define KOYORI_ATOM_ECHO
#include <KoyoriNano.h>
#ifdef KOYORI_ATOM_ECHO
#include <KoyoriNanoI2S.h>
KoyoriNanoI2S speaker;
constexpr int buttonPin=39, ledPin=27;

bool buttonPressed() {
  static bool last=false, stable=false;
  static unsigned changed=0;
  bool down=digitalRead(buttonPin)==LOW;
  if (down!=last) { last=down; changed=millis(); }
  if (stable==down || millis()-changed<30) return false;
  stable=down;
  return down;
}
#else
#include <KoyoriNanoM5.h>
KoyoriNanoM5 speaker;
#endif
KoyoriNano voice;

bool ready, pending;
String line;
bool overflow;
void setup() {
#ifdef KOYORI_ATOM_ECHO
  pinMode(buttonPin,INPUT);
  ready=speaker.begin(19,33,22) && voice.begin(speaker); // NS4168 BCLK, WS, DATA
  voice.setVolume(15);
  rgbLedWrite(ledPin,ready?0:12,ready?8:0,0);
  Serial.begin(115200);
  Serial.println("Koyori / Send TERMS for voice terms");
#else
  ready=speaker.begin() && voice.begin(speaker);
  Serial.begin(115200);
  if (!ready) return;
  M5.Display.println("Koyori");
  M5.Display.println("Voice terms:");
  M5.Display.println("See README");
#endif
}
void speak(const String& text) {
  if (pending || !voice.sayAsync(text)) Serial.println("BUSY");
  else {
    pending=true;
    Serial.println("START");
#ifdef KOYORI_ATOM_ECHO
    rgbLedWrite(ledPin,0,0,12);
#endif
  }
}
void loop() {
  if (pending && !voice.isSpeaking()) {
    pending=false;
    if (voice.wait()) Serial.printf("DONE %s\n",voice.accent());
    else Serial.printf("ERR %s\n",voice.error());
#ifdef KOYORI_ATOM_ECHO
    rgbLedWrite(ledPin,0,8,0);
#endif
  }
#ifdef KOYORI_ATOM_ECHO
  if (ready && buttonPressed()) {
    if (pending) voice.stop();
    else speak("こんにちは、こよりです。");
  }
#endif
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
    else speak(line);
    line=""; overflow=false;
  }
  delay(1);
}
