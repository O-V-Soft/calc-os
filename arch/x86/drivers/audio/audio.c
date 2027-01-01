#include <sound.h>

#define MAX_AUDIO_DEVICES 4

static struct audio_device* registered_devices[MAX_AUDIO_DEVICES];

void register_audio_device(struct audio_device *dev) {
    for (int i = 0; i < MAX_AUDIO_DEVICES; i++) {
        if (registered_devices[i] == 0) {
            registered_devices[i] = dev;
            return;
        }
    }
}

audio_device_t *get_primary_audio_device() {
    for (int i = 0; i < MAX_AUDIO_DEVICES; i++) {
        if (registered_devices[i] != 0) {
            return registered_devices[i];
        }
    }
    return 0;
}
