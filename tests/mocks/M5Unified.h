#pragma once
#include <cassert>
#include <stddef.h>
#include <cstdint>
#include <deque>
#include <vector>

// Keep buffer pointers until simulated playback, as M5Unified does.
struct SpeakerMock {
  struct Chunk { const int16_t* data; size_t n; };
  std::deque<Chunk> queue;
  std::vector<int16_t> played;
  bool accept=true;
  bool begin() { return true; }
  void setVolume(int) {}
  size_t isPlaying(int) { return queue.size(); }
  bool playRaw(const int16_t* p,size_t n,int rate,bool stereo,int repeat,int ch) {
    assert(rate==24000 && !stereo && repeat==1 && ch==0);
    assert(n>0 && queue.size()<2);
    if (!accept) return false;
    queue.push_back({p,n});
    return true;
  }
  void stop(int) { queue.clear(); }
  void tick() {
    if (queue.empty()) return;
    auto x=queue.front();
    played.insert(played.end(),x.data,x.data+x.n);
    queue.pop_front();
  }
};
namespace m5 { enum class board_t { board_M5AtomS3R }; }
struct BoardMock {
  SpeakerMock Speaker;
  struct Config {
    m5::board_t fallback_board;
    struct { bool atomic_spk,atomic_echo; } external_speaker;
    bool internal_mic;
  };
  Config config() { return {}; }
  void begin(const Config&) {}
};
inline BoardMock M5;
inline unsigned ticks;
inline unsigned millis() { return ticks; }
inline void delay(int ms) { ticks+=ms; M5.Speaker.tick(); }
