#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>

typedef struct audio_device {
    int (*init)();
    void (*put_sample)(uint8_t sample);
    void (*play)();
    void (*set_data)(uint8_t *pcm, uint32_t size, uint32_t step_delay);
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

void sb_register();

#endif 
