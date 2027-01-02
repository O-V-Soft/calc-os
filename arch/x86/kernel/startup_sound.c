#include <stdint.h>
#include <sound.h>

#define BEEP_RATE 100
#define BEEP_SEC 10
#define BEEP_SAMPLES (BEEP_RATE * BEEP_SEC)
#define WAVE_LUT_SIZE 64

static uint16_t beep_pcm[BEEP_SAMPLES];
static ALuint beep_buf = 0;
static ALuint beep_src = 0;
static uint32_t wave_lut[WAVE_LUT_SIZE];
static uint32_t wave_lut_ready = 0;

static void init_startup_sound() {
    uint32_t i;

    for (i = 0; i < WAVE_LUT_SIZE; i++) {
        uint32_t tri;
        uint32_t sq_tri;

        if (i < 16) {
            tri = 1000u + ((i * 1000u) / 16u);
        } else if (i < 48) {
            tri = 2000u - (((i - 16u) * 2000u) / 32u);
        } else {
            tri = ((i - 48u) * 1000u) / 16u;
        }

        sq_tri = (tri * tri) / 2000u;
        wave_lut[i] = (tri + sq_tri) / 2u;
    }

    wave_lut_ready = 1u;
}

void fill_startup_sound(uint16_t *dst, uint32_t total_samples, uint32_t sample_rate) {
    uint32_t i;
    uint32_t phase = 0;
    uint32_t rise_samples;
    uint32_t fade_in;
    uint32_t fade_out;

    if (dst == 0 || total_samples == 0 || sample_rate == 0) {
        return;
    }

    if (wave_lut_ready == 0) {
        init_startup_sound();
    }

    rise_samples = (sample_rate * 3u) / 2u;
    if (rise_samples < 1u) {
        rise_samples = 1u;
    }
    if (rise_samples > total_samples) {
        rise_samples = total_samples;
    }

    fade_in = 15u;
    fade_out = 25u;

    for (i = 0; i < total_samples; i++) {
        uint32_t freq;
        uint32_t env;
        uint32_t step;
        uint32_t idx;
        uint32_t sample;

        if (i < rise_samples) {
            freq = 440u + ((i * 660u) / rise_samples);
        } else {
            freq = 1100u;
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

        idx = (phase >> 10) & (WAVE_LUT_SIZE - 1u);
        sample = (wave_lut[idx] * env) / 1000u;
        sample = (sample * 16u) + 16384u;

        if (sample > 65535u) {
            sample = 65535u;
        }

        dst[i] = (uint16_t)sample;

        step = (freq * 65536u) / sample_rate;
        phase = phase + step;
        if (phase >= 65536u) {
            phase = phase - 65536u;
        }
    }
}

void play_startup_sound() {
    fill_pleasant_fast_rise(beep_pcm, BEEP_SAMPLES, BEEP_RATE);

    if (beep_buf == 0) {
        alGenBuffers(1, &beep_buf);
    }
    if (beep_src == 0) {
        alGenSources(1, &beep_src);
    }

    alBufferData(
        beep_buf,
        AL_FORMAT_MONO16,
        (const short*)beep_pcm,
        (ALsizei)(BEEP_SAMPLES * sizeof(uint16_t)),
        BEEP_RATE
    );
    alSourcei(beep_src, AL_LOOPING, AL_FALSE);
    alSourcei(beep_src, AL_GAIN, 100);
    alSourcei(beep_src, AL_BUFFER, (ALint)beep_buf);
    alSourcePlay(beep_src);
}
