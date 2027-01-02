#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>
#include <al.h>

typedef struct audio_device {
    int (*init)();
    void (*play)(const ALBuffer *buf);
} audio_device_t;

#define SB_BASE       0x220
#define SB_RESET      (SB_BASE + 0x06)
#define SB_READ_DATA  (SB_BASE + 0x0A)
#define SB_WRITE_CMD  (SB_BASE + 0x0C)
#define SB_WRITE_STAT (SB_BASE + 0x0C)
#define SB_READ_STAT  (SB_BASE + 0x0E)
#define SB_CMD_DIRECT 0x10

void register_audio_device(struct audio_device *dev);
audio_device_t *get_primary_audio_device();

void register_pcspk_device();

void play_startup_sound();

#endif 
