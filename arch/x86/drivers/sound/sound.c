#include <video.h>
#include <utils.h>
#include <keyboard.h>
#include <stdint.h>
#include <sound.h>
#include <al.h>

static short sound_samples[AL_MIX_SAMPLES];
static ALsizei sound_index = 0;
static ALsizei sound_count = 0;

void sound_set_freq(uint32_t hz) {
    uint32_t divisor;

    if (hz == 0) {
        sound_stop();
        return;
    }

    divisor = PIT_BASE_FREQ / hz;
    if (divisor == 0) {
        divisor = 1;
    }
    if (divisor > 65535) {
        divisor = 65535;
    }

    outb(PIT_COMMAND, 0xB6);
    outb(PIT_CHANNEL2, (unsigned char)(divisor & 0xFF));
    outb(PIT_CHANNEL2, (unsigned char)((divisor >> 8) & 0xFF));
}

void sound_init() {
    unsigned char tmp = inb(SOUND_PORT);
    outb(SOUND_PORT, (unsigned char)(tmp | 0x03));
}

void sound_stop() {
    unsigned char tmp = inb(SOUND_PORT);
    outb(SOUND_PORT, (unsigned char)(tmp & 0xFC));
}

void sound_tick() {
    short sample;
    int normal;
    uint32_t freq;

    if (sound_index >= sound_count) {
        alMixUpdate(sound_samples, AL_MIX_SAMPLES);
        sound_index = 0;
        sound_count = AL_MIX_SAMPLES;
    }

    sample = sound_samples[sound_index];
    sound_index++;

    normal = ((int)sample + 32768) / 256;
    if (normal < 1) {
        normal = 1;
    }
    if (normal > 256) {
        normal = 256;
    }

    freq = (uint32_t)(200 + normal * 16);
    sound_set_freq(freq);
}