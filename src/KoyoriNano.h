#pragma once
#include "KoyoriVoice.h"
#include <atomic>
#ifdef ARDUINO
#include <Arduino.h>
#else
#include <thread>
#endif

// Output is borrowed. write() must consume/copy the temporary samples.
// finish() drains queued PCM on success and discards it on cancellation.
class KoyoriOutput {
public:
  virtual bool write(const int16_t*, size_t) = 0;
  virtual bool finish(const std::atomic<bool>& cancel) { return !cancel.load(); }
  virtual ~KoyoriOutput() = default;
};

class KoyoriNano {
public:
  KoyoriNano() = default;
  ~KoyoriNano();
  KoyoriNano(const KoyoriNano&) = delete;
  KoyoriNano& operator=(const KoyoriNano&) = delete;
  bool begin(KoyoriOutput& output);
  bool begin(koyori::Sink callback);
  bool prepare(const char* text);
  bool play();
  bool say(const char* text);
  bool sayAsync(const char* text);
#ifdef ARDUINO
  bool prepare(const String& s) { return prepare(s.c_str()); }
  bool say(const String& s) { return say(s.c_str()); }
  bool sayAsync(const String& s) { return sayAsync(s.c_str()); }
#endif
  bool isSpeaking() const { return running.load(); }
  void stop() { cancel.store(true); }
  bool wait();
  bool setSpeed(float value);
  bool setPitch(float value);
  bool setVolume(int percent);
  const char* error() const { return isSpeaking() ? "busy" : message.c_str(); }
  const char* accent() const { return isSpeaking() ? "" : voice.accent().c_str(); }
  const char* kana() const { return isSpeaking() ? "" : voice.kana().c_str(); }
  const char* phones() const { return isSpeaking() ? "" : voice.phones().c_str(); }
  int phoneCount() const { return isSpeaking() ? 0 : voice.phoneCount(); }
private:
  enum class Job { Prepare, Play, Say };
  bool start(Job, const char*, bool);
  void run();
  static bool send(const int16_t*, int);
  koyori::Voice voice;
  koyori::Controls controls;
  KoyoriOutput* output = nullptr;
  koyori::Sink callback = nullptr;
  std::atomic<bool> running{false}, cancel{false};
  std::string pending, message;
  Job job = Job::Say;
  bool success = false;
#ifndef ARDUINO
  std::thread worker;
#endif
};
