#pragma once
#include <M5Unified.h>
#include "KoyoriNano.h"

// Use channel 0 exclusively. M5Unified retains the PCM pointer until playback.
class KoyoriNanoM5 : public KoyoriOutput {
  static constexpr int block=1024;
  int16_t buffers[3][block];
  unsigned slot=0, used=0;
  bool ready=false;
  bool flush() {
    if (!used) return true;
    unsigned t=millis();
    while (M5.Speaker.isPlaying(0)>=2) {
      if (millis()-t>1000) return false;
      delay(1);
    }
    if (!M5.Speaker.playRaw(buffers[slot],used,24000,false,1,0)) return false;
    slot=(slot+1)%3;
    used=0;
    return true;
  }
public:
  // Pass false after initializing M5Unified yourself (e.g. CoreS3).
  bool begin(bool echoBase=true) {
    if (echoBase) {
      auto cfg=M5.config();
      cfg.fallback_board=m5::board_t::board_M5AtomS3R;
      cfg.external_speaker.atomic_spk=false;
      cfg.external_speaker.atomic_echo=true;
      cfg.internal_mic=false;
      M5.begin(cfg);
    }
    ready=M5.Speaker.begin();
    if (ready) M5.Speaker.setVolume(60);
    return ready;
  }
  bool write(const int16_t* p,size_t n) override {
    if (!ready) return false;
    while (n--) {
      buffers[slot][used++]=*p++;
      if (used==block && !flush()) return false;
    }
    return true;
  }
  bool finish(const std::atomic<bool>& cancel) override {
    if (!ready) return false;
    bool ok=!cancel && flush();
    used=0;
    unsigned t=millis();
    while (M5.Speaker.isPlaying(0)) {
      if (!ok || cancel || millis()-t>1000) {
        M5.Speaker.stop(0);
        ok=false;
      }
      if (millis()-t>1500) { ready=false; return false; }
      delay(1);
    }
    return ok && !cancel;
  }
};
