#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>

#define PIT_CHANNEL2 0x42
#define PIT_COMMAND 0x43
#define SOUND_PORT 0x61
#define PIT_BASE_FREQ 1193182

void sound_init();
void sound_stop();
void sound_set_freq(uint32_t hz);
void sound_tick();

#endif 