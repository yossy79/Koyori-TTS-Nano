#include "KoyoriNano.h"
#include <cstring>

// The model and FFT workspace are shared across instances.
static std::atomic<KoyoriNano*> active{nullptr};

KoyoriNano::~KoyoriNano() { stop(); wait(); }

bool KoyoriNano::begin(KoyoriOutput& out) {
  if (isSpeaking()) return false;
  output=&out; callback=nullptr; message.clear();
  return true;
}
bool KoyoriNano::begin(koyori::Sink fn) {
  if (isSpeaking() || !fn) return false;
  callback=fn; output=nullptr; message.clear();
  return true;
}
bool KoyoriNano::setSpeed(float v) {
  if (isSpeaking() || !(v>=.5f && v<=2)) return false;
  controls.speed=v; return true;
}
bool KoyoriNano::setPitch(float v) {
  if (isSpeaking() || !(v>=.5f && v<=2)) return false;
  controls.pitch=v; return true;
}
bool KoyoriNano::setVolume(int v) {
  if (isSpeaking() || v<0 || v>100) return false;
  controls.gain=v*.01f; return true;
}
bool KoyoriNano::prepare(const char* s) { return start(Job::Prepare,s,false); }
bool KoyoriNano::play() { return start(Job::Play,nullptr,false); }
bool KoyoriNano::say(const char* s) { return start(Job::Say,s,false); }
bool KoyoriNano::sayAsync(const char* s) { return start(Job::Say,s,true); }

bool KoyoriNano::wait() {
#ifdef ARDUINO
  while (isSpeaking()) delay(1);
#else
  if (worker.joinable()) worker.join();
#endif
  return success;
}

bool KoyoriNano::start(Job op,const char* text,bool async) {
  if (isSpeaking()) return false;
  wait();
  success=false;
  if (op!=Job::Prepare && !output && !callback) { message="call begin first"; return false; }
  if (op!=Job::Play && (!text || strlen(text)>1024)) { message="invalid input length"; return false; }
  KoyoriNano* idle=nullptr;
  if (!active.compare_exchange_strong(idle,this)) { message="engine busy"; return false; }
  job=op; pending=text?text:""; message.clear();
  cancel=false; running=true;
#ifdef ARDUINO
  // Never put G2P and synthesis on the small Arduino loop stack.
  if (xTaskCreate([](void* arg){
        static_cast<KoyoriNano*>(arg)->run();
        vTaskDelete(nullptr);
      },"koyori",16384,this,1,nullptr)!=pdPASS) {
    active=nullptr; message="task allocation failed"; running=false; return false;
  }
#else
  if (!async) { run(); return success; }
  worker=std::thread(&KoyoriNano::run,this);
#endif
  return async || wait();
}

bool KoyoriNano::send(const int16_t* p,int n) {
  auto* self=active.load();
  if (!self || self->cancel) return false;
  return self->output ? self->output->write(p,n) : self->callback(p,n);
}

void KoyoriNano::run() {
  bool ok=job==Job::Play || voice.prepare(pending);
  if (ok && job!=Job::Prepare && !cancel) {
    ok=voice.play(send,controls);
    if (output) {
      if (!ok && !cancel) {
        const std::atomic<bool> abort{true};
        output->finish(abort);
      } else if (!output->finish(cancel)) ok=false;
    }
  }
  success=ok && !cancel;
  if (!success) message=cancel ? "stopped" : (voice.error().empty() ? "output failed" : voice.error());
  active=nullptr;
  running=false;
}
