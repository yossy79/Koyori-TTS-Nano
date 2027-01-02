#pragma once
#include <cstdint>
namespace koyori {
constexpr int sampleRate=24000, maxPhones=64, maxFrames=180, exampleCount=7;
struct Input {const float* x; int n;};
using Sink=bool (*)(const int16_t*,int);
Input example(int index);
// Synchronous. Sink receives temporary PCM blocks. Only one active call.
// A34 raw 18-column input. Legacy examples use render().
// speed: 0.5 to 4, pitch: 0.5 to 2, gain: 0 to 1.
// frames: optional length of each phone, in PCM blocks of 128 samples, 1 to
// maxFrames, not scaled by speed. 0 leaves that phone to the model. frameCount
// must match the number of phones.
struct Controls { float speed=1, pitch=1, gain=1; const int* frames=nullptr; int frameCount=0; };
bool renderControlled(Input input, Sink sink, Controls controls);
bool renderRaw(Input input, Sink sink, bool realFFT=true);
bool render(Input input, Sink sink, bool realFFT=true);
}
