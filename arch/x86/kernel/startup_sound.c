#include <stdint.h>
#include <sound.h>

#define STARTUP_RATE 100u
#define STARTUP_SEC 3u
#define STARTUP_SAMPLES (STARTUP_RATE * STARTUP_SEC)

static uint16_t startup_freq_buf[STARTUP_SAMPLES];
static ALuint startup_buf = 0u;
static ALuint startup_src = 0u;

void init_startup_sound(void) {
    uint32_t i;

    for (i = 0u; i < STARTUP_SAMPLES; i++) {
        startup_freq_buf[i] = 0u;
    }
}

void fill_startup_sound(uint16_t *dst, uint32_t total_samples, uint32_t sample_rate) {
    uint32_t i;
    uint32_t f_start = 440u;
    uint32_t f_end = 990u;

    if (dst == 0u || total_samples == 0u || sample_rate == 0u) {
        return;
    }

    if (total_samples == 1u) {
        dst[0] = (uint16_t)f_start;
        return;
    }

    for (i = 0u; i < total_samples; i++) {
        uint32_t freq = f_start + (((f_end - f_start) * i) / (total_samples - 1u));
        dst[i] = (uint16_t)freq;
    }
}

void play_startup_sound(void) {
    fill_startup_sound(startup_freq_buf, STARTUP_SAMPLES, STARTUP_RATE);

    if (startup_buf == 0u) {
        alGenBuffers(1, &startup_buf);
    }
    if (startup_src == 0u) {
        alGenSources(1, &startup_src);
    }

    alBufferData(
        startup_buf,
        AL_FORMAT_MONO16,
        (const short *)startup_freq_buf,
        (ALsizei)(STARTUP_SAMPLES * sizeof(uint16_t)),
        (ALsizei)STARTUP_RATE
    );
    alSourcei(startup_src, AL_LOOPING, AL_FALSE);
    alSourcei(startup_src, AL_GAIN, 100u);
    alSourcei(startup_src, AL_BUFFER, (ALint)startup_buf);
    alSourcePlay(startup_src);
}
