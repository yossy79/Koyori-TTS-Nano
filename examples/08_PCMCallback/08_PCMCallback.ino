#include <KoyoriNano.h>

KoyoriNano voice;
uint32_t samples;
int peak;
bool consume(const int16_t* pcm,int n) {
  for (int i=0;i<n;i++) {
    int a=abs(int(pcm[i]));
    if (a>peak) peak=a;
  }
  samples+=n;
  return true;
}
void setup() {
  Serial.begin(115200);
  delay(1500);
  voice.begin(consume);
  if (voice.say("こんにちは、こよりです。"))
    Serial.printf("%lu samples at 24000 Hz, peak %d\n",(unsigned long)samples,peak);
  else Serial.println(voice.error());
}
void loop() { delay(10); }
