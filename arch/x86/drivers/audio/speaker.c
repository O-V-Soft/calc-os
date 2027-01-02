#include <stdint.h>
#include <sound.h>
#include <mm.h>
#include <idt.h>
#include <video.h>

#define PIT_CH2_DATA 0x42
#define PIT_CMD      0x43
#define PCSPK_PORT   0x61

static void pcspk_enable(uint32_t freq_hz) {
    uint32_t divisor;
    uint8_t status;

    if (freq_hz < 20) {
        freq_hz = 20;
    }
    if (freq_hz > 20000) {
        freq_hz = 20000;
    }

    divisor = 1193180u / freq_hz;
    if (divisor == 0) {
        divisor = 1;
    }

    outb(PIT_CMD, 0xB6);
    outb(PIT_CH2_DATA, (uint8_t)(divisor & 0xFFu));
    outb(PIT_CH2_DATA, (uint8_t)((divisor >> 8) & 0xFFu));

    status = inb(PCSPK_PORT);
    outb(PCSPK_PORT, (uint8_t)(status | 0x03u));
}

static void pcspk_disable() {
    uint8_t status = inb(PCSPK_PORT);
    outb(PCSPK_PORT, (uint8_t)(status & ~0x03u));
}

static void pcspk_play_buffer(const ALBuffer *buf) {
    uint32_t total_samples;
    uint32_t step;
    uint32_t i;

    if (buf == 0 || buf->data == 0 || buf->size <= 0) {
        return;
    }

    if (buf->format == AL_FORMAT_STEREO16) {
        total_samples = (uint32_t)buf->size / 4u;
        step = 2u;
    } else {
        total_samples = (uint32_t)buf->size / 2u;
        step = 1u;
    }

    if (total_samples == 0) {
        return;
    }

    for (i = 0; i < total_samples; i++) {
        int s;
        uint32_t mag;
        uint32_t freq;

        if (buf->format == AL_FORMAT_STEREO16) {
            int l = buf->data[i * step];
            int r = buf->data[i * step + 1u];
            s = (l + r) / 2;
        } else {
            s = buf->data[i * step];
        }

        if (s < 0) {
            mag = (uint32_t)(-s);
        } else {
            mag = (uint32_t)s;
        }

        freq = 200u + ((mag * 2000u) >> 15);
        pcspk_enable(freq);
        delay_ticks(1);
    }

    pcspk_disable();
}

audio_device_t pcspk_device = {
    .init = NULL,
    .play = pcspk_play_buffer
};

void register_pcspk_device() {
    register_audio_device(&pcspk_device);
}