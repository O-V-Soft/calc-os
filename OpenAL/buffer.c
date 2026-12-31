#include <al.h>

ALBuffer al_buffers[AL_MAX_BUFFERS];

void alGenBuffers(ALsizei count, ALuint *buffers) {
    ALsizei generated = 0;
    ALint i;

    if (buffers == 0 || count <= 0) {
        return;
    }

    for (i = 1; i < AL_MAX_BUFFERS && generated < count; i++) {
        if (al_buffers[i].active == AL_FALSE) {
            al_buffers[i].active = AL_TRUE;
            al_buffers[i].data = 0;
            al_buffers[i].size = 0;
            al_buffers[i].frequency = 48000;
            al_buffers[i].format = AL_FORMAT_STEREO16;
            buffers[generated++] = i;
        }
    }
}

void alDeleteBuffers(ALsizei count, const ALuint *buffers) {
    ALsizei deleted = 0;
    ALint i;

    if (buffers == 0 || count <= 0) {
        return;
    }

    for (i = 0; i < count && deleted < count; i++) {
        ALuint buffer = buffers[i];
        if (buffer > 0 && buffer < AL_MAX_BUFFERS && al_buffers[buffer].active == AL_TRUE) {
            al_buffers[buffer].active = AL_FALSE;
            deleted++;
        }
    }
}

void alBufferData(ALuint buffer, ALenum format, const void *data, ALsizei size, ALsizei freq) {
    if (buffer > 0 && buffer < AL_MAX_BUFFERS && al_buffers[buffer].active == AL_TRUE) {
        al_buffers[buffer].data = (const short*)data;
        al_buffers[buffer].size = size;
        al_buffers[buffer].frequency = freq;
        al_buffers[buffer].format = format;
    }
}
