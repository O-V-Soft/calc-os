#include <stdint.h>
#include <sound.h>

#define STARTUP_RATE 100u
#define STARTUP_SEC 10u
#define STARTUP_SAMPLES (STARTUP_RATE * STARTUP_SEC)
#define WAVE_LUT_SIZE 64u

static uint16_t startup_pcm[STARTUP_SAMPLES];
static ALuint startup_buf = 0u;
static ALuint startup_src = 0u;
static uint32_t wave_lut[WAVE_LUT_SIZE];
static uint32_t wave_lut_ready = 0u;

void init_startup_sound(void) {
    uint32_t i;

    for (i = 0u; i < WAVE_LUT_SIZE; i++) {
        uint32_t val;

        if (i < 16u) {
            val = 500u + ((i * 500u) / 16u);
        } else if (i < 48u) {
            val = 1000u - (((i - 16u) * 1000u) / 32u);
        } else {
            val = ((i - 48u) * 500u) / 16u;
        }

        wave_lut[i] = val;
    }

    wave_lut_ready = 1u;
}

void fill_startup_sound(uint16_t *dst, uint32_t total_samples, uint32_t sample_rate) {
    uint32_t i;
    uint32_t phase = 0u;
    uint32_t rise_samples;
    uint32_t fade_in;
    uint32_t fade_out;

    if (dst == 0u || total_samples == 0u || sample_rate == 0u) {
        return;
    }

    if (wave_lut_ready == 0u) {
        init_startup_sound();
    }

    rise_samples = sample_rate;
    if (rise_samples < 1u) {
        rise_samples = 1u;
    }
    if (rise_samples > total_samples) {
        rise_samples = total_samples;
    }

    fade_in = 15u;
    fade_out = 25u;

    for (i = 0u; i < total_samples; i++) {
        uint32_t freq;
        uint32_t env;
        uint32_t step;
        uint32_t idx;
        uint32_t amp;
        uint32_t sample;

        if (i < rise_samples) {
            freq = 180u + ((i * 180u) / rise_samples);
        } else {
            freq = 360u;
        }

        env = 1000u;
        if (i < fade_in) {
            env = (i * 1000u) / fade_in;
        }
        if (total_samples - i < fade_out) {
            uint32_t rem_env = ((total_samples - i) * 1000u) / fade_out;
            if (rem_env < env) {
                env = rem_env;
            }
        }

        amp = 200u + ((i * 600u) / total_samples);
        idx = (phase >> 10) & (WAVE_LUT_SIZE - 1u);
        sample = (((wave_lut[idx] * amp) / 1000u) * env) / 1000u;
        sample = 32768u + sample;

        if (sample > 65535u) {
            sample = 65535u;
        }

        dst[i] = (uint16_t)sample;

        step = (freq * 65536u) / sample_rate;
        phase = (phase + step) & 65535u;
    }
}

void play_startup_sound(void) {
    if (wave_lut_ready == 0u) {
        init_startup_sound();
    }

    fill_startup_sound(startup_pcm, STARTUP_SAMPLES, STARTUP_RATE);

    if (startup_buf == 0u) {
        alGenBuffers(1, &startup_buf);
    }
    if (startup_src == 0u) {
        alGenSources(1, &startup_src);
    }

    alBufferData(
        startup_buf,
        AL_FORMAT_MONO16,
        (const short*)startup_pcm,
        (ALsizei)(STARTUP_SAMPLES * sizeof(uint16_t)),
        (ALsizei)STARTUP_RATE
    );
    alSourcei(startup_src, AL_LOOPING, AL_FALSE);
    alSourcei(startup_src, AL_GAIN, 100);
    alSourcei(startup_src, AL_BUFFER, (ALint)startup_buf);
    alSourcePlay(startup_src);
}
