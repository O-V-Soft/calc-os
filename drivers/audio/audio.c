#include <sound.h>

#define MAX_AUDIO_DEVICES 4

static struct audio_device* registered_devices[MAX_AUDIO_DEVICES];
static int audio_device_count = 0;

void register_audio_device(struct audio_device *dev) {
    if (audio_device_count < MAX_AUDIO_DEVICES && dev != 0) {
        registered_devices[audio_device_count++] = dev;
    }
}

audio_device_t *get_primary_audio_device() {
    if (audio_device_count > 0) {
        return registered_devices[0]; 
    }
    return 0;
}
