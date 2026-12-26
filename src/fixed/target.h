#pragma once
// ESP32-C3 has no FPU, so it uses the integer synthesis path in this folder.
// KOYORI_FIXED can also be defined by hand, for example to test it on a PC.
#if defined(ARDUINO_ARCH_ESP32) && !defined(KOYORI_FIXED)
#include <sdkconfig.h>
#ifdef CONFIG_IDF_TARGET_ESP32C3
#define KOYORI_FIXED
#endif
#endif
