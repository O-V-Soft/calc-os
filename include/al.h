#ifndef AL_H
#define AL_H
#include <stdint.h>

#define AL_MAX_BUFFERS 256
#define AL_MAX_SOURCES 256
#define AL_MIX_SAMPLES 2048

#define AL_TRUE 1
#define AL_FALSE 0

#define AL_NONE 0
#define AL_BUFFER 0x1009
#define AL_LOOPING 0x1007
#define AL_GAIN 0x100A
#define AL_SOURCE_STATE 0x1010
#define AL_INITIAL 0x1011
#define AL_PLAYING 0x1012
#define AL_PAUSED 0x1013
#define AL_STOPPED 0x1014

#define AL_FORMAT_MONO16 0x1101
#define AL_FORMAT_STEREO16 0x1103

typedef int ALsizei;
typedef uint32_t ALuint;
typedef int ALint;
typedef int ALenum;

typedef struct ALBuffer {
    const short *data;
    ALsizei size;
    ALsizei frequency;
    ALenum format;
    uint8_t active;
} ALBuffer;

typedef struct ALSource {
    ALuint buffer;
    ALuint position;
    ALenum state;
    ALint looping;
    ALint gain;
    uint8_t active;
} ALSource;

extern ALBuffer al_buffers[AL_MAX_BUFFERS];
extern ALSource al_sources[AL_MAX_SOURCES];

void alGenBuffers(ALsizei count, ALuint *buffers);
void alDeleteBuffers(ALsizei count, const ALuint *buffers);
void alBufferData(ALuint buffer, ALenum format, const void *data, ALsizei size, ALsizei freq);

void alGenSources(ALsizei count, ALuint *sources);
void alDeleteSources(ALsizei count, const ALuint *sources);
void alSourcei(ALuint source, ALenum param, ALint value);
void alGetSourcei(ALuint source, ALenum param, ALint *value);
void alSourcePlay(ALuint source);
void alSourcePause(ALuint source);
void alSourceStop(ALuint source);

void alMixUpdate(short *output, ALsizei sample_count);
short *alGetMixBuffer();

#endif