#include <al.h>

static short clamp_sample(int sample) {
    if (sample > 32767) return 32767;
    if (sample < -32768) return -32768;

    return (short)sample;
}

void alMixUpdate(short *output, ALsizei sample_count) {
    ALsizei i;
    ALuint s;
    ALSource *source;
    ALBuffer *buffer;
    ALuint total_samples;
    int sample;

    if (output == 0 || sample_count <= 0) {
        return;
    }

    for (i = 0; i < sample_count; i++) {
        output[i] = 0;
    }

    for (s = 1; s < AL_MAX_SOURCES; s++) {
        source = &al_sources[s];

        if (source->active == 0 || source->state != AL_PLAYING || source->buffer == AL_NONE) {
            continue;
        }

        if (source->buffer > AL_MAX_BUFFERS || al_buffers[source->buffer].active == 0) {
            continue;
        }

        buffer = &al_buffers[source->buffer];
        total_samples = (ALuint)(buffer->size / 2);

        if (buffer->data == 0 || total_samples == 0) {
            continue;
        }

        for (i = 0; i < sample_count; i++) {
            if (source->position >= total_samples) {
                if (source->looping == AL_TRUE) {
                    source->position = 0;
                } else {
                    source->state = AL_STOPPED;
                    source->position = 0;
                    break;
                }
            }

            sample = buffer->data[source->position] * source->gain / 100;
            output[i] = clamp_sample((int)output[i] + sample);
            source->position++;
        }
    }
}
