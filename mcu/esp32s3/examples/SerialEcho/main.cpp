#include "KoyoriVoice.h"
#include "../../library/speaker.h"
#include "../../library/voice_notice.h"

static koyori::Voice voice;
static bool ready;
static void face(int) {} // No screen updates inside the audio callback.

static void status(const char* text) {
  M5.Display.fillScreen(0);
  M5.Display.setCursor(3, 10);
  M5.Display.setTextSize(2);
  M5.Display.printf("Koyori\nNano\n\n%s", text);
  M5.Display.setTextSize(1);
  M5.Display.setCursor(3, 104);
  M5.Display.printf("Tsukuyomi-chan\nUSB: /terms");
}

static void request(const std::string& line) {
  if (line == "/terms") {
    Serial.println(voiceNotice);
    Serial.println("OK terms");
    return;
  }
  if (line == "/info") {
    Serial.printf("OK Nano model=Tsukuyomi-chan speaker=%d rate=24000 limit=64 heap=%u psram=%u\n",
                  ready, ESP.getFreeHeap(), ESP.getFreePsram());
    return;
  }
  const bool preview = line.compare(0, 2, "p ") == 0;
  const bool prefix = preview || line.compare(0, 2, "t ") == 0;
  unsigned start = micros();
  if (!voice.prepare(prefix ? line.substr(2) : line)) {
    Serial.printf("ERR %s\n", voice.error().c_str());
    return;
  }
  unsigned readUs = micros() - start;
  Serial.printf("KANA %s\nACCENT %s\nPHONES %s\n", voice.kana().c_str(),
                voice.accent().c_str(), voice.phones().c_str());
  if (preview) {
    Serial.printf("OK phones=%d read_us=%u\n", voice.phoneCount(), readUs);
    return;
  }
  if (!ready || M5.Speaker.isPlaying(0)) {
    Serial.println("ERR speaker unavailable or busy");
    return;
  }
  status("Speaking");
  slot = used = under = at = 0;
  start = micros();
  bool ok = voice.play(playBlock) && flushAudio();
  unsigned submitUs = micros() - start;
  unsigned wait = millis();
  while (M5.Speaker.isPlaying(0) && millis() - wait < 3500) delay(2);
  ok = ok && !M5.Speaker.isPlaying(0);
  status(ok ? "Ready" : "Error");
  Serial.printf("%s phones=%d samples=%d gaps=%d read_us=%u submit_us=%u\n",
                ok ? "OK" : "ERR audio", voice.phoneCount(), at, under, readUs, submitUs);
}

void setup() {
  auto cfg = M5.config();
  cfg.fallback_board = m5::board_t::board_M5AtomS3R;
  cfg.external_speaker.atomic_spk = false;
  cfg.external_speaker.atomic_echo = true;
  cfg.internal_mic = false;
  M5.begin(cfg);
  Serial.setRxBufferSize(4096);
  Serial.begin(115200);
  Serial.println(voiceNotice);
  ready = M5.Speaker.begin();
  M5.Speaker.setVolume(70);
  status(ready ? "Ready" : "No audio");
}

void loop() {
  static std::string line;
  static bool overflow = false;
  M5.update();
  if (M5.BtnA.wasClicked()) request("こんにちは、オンセーゴーセーのデモです。");
  while (Serial.available()) {
    int c = Serial.read();
    if (c < 0) break;
    if (c == '\r') continue;
    if (c == '\n') {
      if (overflow) Serial.println("ERR line too long");
      else if (!line.empty()) request(line);
      line.clear();
      overflow = false;
      break;
    }
    if (line.size() >= 1026) overflow = true;
    else line.push_back(char(c));
  }
  delay(2);
}
