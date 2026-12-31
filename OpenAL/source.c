#include <al.h>

ALSource al_sources[AL_MAX_SOURCES];

void alGenSources(ALsizei count, ALuint *sources) {
    ALsizei generated = 0;
    ALint i;

    if (sources == 0 || count <= 0) {
        return;
    }

    for (i = 1; i < AL_MAX_SOURCES && generated < count; i++) {
        if (al_sources[i].active == AL_FALSE) {
            al_sources[i].active = AL_TRUE;
            al_sources[i].buffer = 0;
            al_sources[i].position = 0;
            al_sources[i].state = AL_INITIAL;
            al_sources[i].looping = AL_FALSE;
            al_sources[i].gain = 100;
            sources[generated++] = i;
        }
    }
}

void alDeleteSources(ALsizei count, const ALuint *sources) {
    ALsizei deleted = 0;
    ALint i;

    if (sources == 0 || count <= 0) {
        return;
    }

    for (i = 0; i < count && deleted < count; i++) {
        ALuint source = sources[i];
        if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
            al_sources[source].active = AL_FALSE;
            deleted++;
        }
    }
}

void alSourcei(ALuint source, ALenum param, ALint value) {
    if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
        switch (param) {
            case AL_BUFFER:
                al_sources[source].buffer = value;
                al_sources[source].position = 0;
                break;
            case AL_LOOPING:
                al_sources[source].looping = value;
                break;
            case AL_GAIN:
                al_sources[source].gain = value;
                break;
            default:
                break;
        }
    }
}

void alGetSourcei(ALuint source, ALenum param, ALint *value) {
    if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
        switch (param) {
            case AL_BUFFER:
                *value = al_sources[source].buffer;
                break;
            case AL_LOOPING:
                *value = al_sources[source].looping;
                break;
            case AL_GAIN:
                *value = al_sources[source].gain;
                break;
            case AL_SOURCE_STATE:
                *value = al_sources[source].state;
                break;
            default:
                break;
        }
    }
}

void alSourcePlay(ALuint source) {
    if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
        al_sources[source].state = AL_PLAYING;
    }
}

void alSourcePause(ALuint source) {
    if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
        al_sources[source].state = AL_PAUSED;
    }
}

void alSourceStop(ALuint source) {
    if (source > 0 && source < AL_MAX_SOURCES && al_sources[source].active == AL_TRUE) {
        al_sources[source].state = AL_STOPPED;
        al_sources[source].position = 0;
    }
}
