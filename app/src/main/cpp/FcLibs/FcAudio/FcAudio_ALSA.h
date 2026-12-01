
#if defined(__linux__) && !defined(__ANDROID__)
#ifndef __FCAUDIO_ALSA_H__
#define __FCAUDIO_ALSA_H__

#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#include <alsa/asoundlib.h>

#define FCAUDIO_MAX_SOUNDS 32
#define FCAUDIO_ALSA_BUFFER_FRAMES 512 

typedef void (*FcAudio_Callback)(int audioId, void* userData);

typedef struct {
    FcAudio_Status_t status;
    int active;
    float volume;
    int isLooping;
    short* buffer;
    ptrdiff_t bufferSizeSamples;
    ptrdiff_t playCursorSamples;
    FcAudio_Callback callback;
    void* userData;
} FcAudio_ALSA_Sound_t;

typedef struct {
    snd_pcm_t* pcmHandle;
    short* mixBuffer;

    FcAudio_ALSA_Sound_t sounds[FCAUDIO_MAX_SOUNDS];
    pthread_t threadHandle;
    pthread_mutex_t lock;
    int isRunning;
} FcAudio_ALSA_t;

FCDEF  void* FcAudio_ALSA_MixerThread(void* param);


FCDEF FcAudio_Error_t FcAudio_ALSA_Init(FcAudio_ALSA_t* audio) {
    int err;
    snd_pcm_hw_params_t* hwParams;
    unsigned int sampleRate;

    if (!audio) return FCERROR_AUDIO_SYSTEM;

    memset(audio, 0, sizeof(FcAudio_ALSA_t));
    pthread_mutex_init(&audio->lock, NULL);

    err = snd_pcm_open(&audio->pcmHandle, "default", SND_PCM_STREAM_PLAYBACK, 0);
    if (err < 0) return FCERROR_AUDIO_INIT_FAILED;

    snd_pcm_hw_params_alloca(&hwParams);
    snd_pcm_hw_params_any(audio->pcmHandle, hwParams);

    snd_pcm_hw_params_set_access(audio->pcmHandle, hwParams, SND_PCM_ACCESS_RW_INTERLEAVED);

    snd_pcm_hw_params_set_format(audio->pcmHandle, hwParams, SND_PCM_FORMAT_S16_LE);

    snd_pcm_hw_params_set_channels(audio->pcmHandle, hwParams, 2);

    sampleRate = 44100;
    snd_pcm_hw_params_set_rate_near(audio->pcmHandle, hwParams, &sampleRate, 0);

    err = snd_pcm_hw_params(audio->pcmHandle, hwParams);
    if (err < 0) {
        snd_pcm_close(audio->pcmHandle);
        return FCERROR_AUDIO_INIT_FAILED;
    }

    audio->mixBuffer = (short*)malloc(FCAUDIO_ALSA_BUFFER_FRAMES * 2 * sizeof(short));
    if (!audio->mixBuffer) {
        snd_pcm_close(audio->pcmHandle);
        return FCERROR_AUDIO_MEMORY_ALLOC;
    }

    audio->isRunning = 1;
    err = pthread_create(&audio->threadHandle, NULL, FcAudio_ALSA_MixerThread, audio);
    if (err != 0) {
        free(audio->mixBuffer);
        snd_pcm_close(audio->pcmHandle);
        return FCERROR_AUDIO_INIT_FAILED;
    }

    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_Shutdown(FcAudio_ALSA_t* audio) {
    int i;
    if (!audio) return FCERROR_AUDIO_SYSTEM;

    pthread_mutex_lock(&audio->lock);
    audio->isRunning = 0;
    pthread_mutex_unlock(&audio->lock);

    pthread_join(audio->threadHandle, NULL);

    if (audio->pcmHandle) {
        snd_pcm_drain(audio->pcmHandle);
        snd_pcm_close(audio->pcmHandle);
    }

    free(audio->mixBuffer);

    for (i = 0; i < FCAUDIO_MAX_SOUNDS; ++i) {
        FcAudio_ALSA_FreeAudio(audio, i);
    }

    pthread_mutex_destroy(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_LoadAudio(FcAudio_ALSA_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath) {
    int slot;
    int i;
    FcAudio_WAV_t* pWav;
    FcAudio_Error_t mError;

    if (!audio || !filepath || !pID_Slot) return FCERROR_AUDIO_SYSTEM;

    slot = -1;
    pWav = NULL;

    pthread_mutex_lock(&audio->lock);
    for (i = 0; i < FCAUDIO_MAX_SOUNDS; ++i) {
        if (!audio->sounds[i].active) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        pthread_mutex_unlock(&audio->lock);
        return FCERROR_AUDIO_LOAD_FAILED;
    }
    pthread_mutex_unlock(&audio->lock);

    mError = FcAudio_WAV(&pWav, filepath);
    if (mError != FCERROR_AUDIO_NOERROR) return mError;

    if (pWav->wBitsPerSample != 16 || pWav->nChannels != 2 || pWav->nSamplesPerSec != 44100) {
        FcAudio_WAV_free(&pWav);
        return FCERROR_AUDIO_INVALID_FORMAT;
    }

    pthread_mutex_lock(&audio->lock);
    audio->sounds[slot].bufferSizeSamples = (DWORD)(pWav->mDataSize / pWav->nBlockAlign);
    audio->sounds[slot].buffer = (short*)malloc(pWav->mDataSize);
    if (!audio->sounds[slot].buffer) {
        pthread_mutex_unlock(&audio->lock);
        FcAudio_WAV_free(&pWav);
        return FCERROR_AUDIO_MEMORY_ALLOC;
    }

    memcpy(audio->sounds[slot].buffer, pWav->mData, pWav->mDataSize);
    FcAudio_WAV_free(&pWav);

    audio->sounds[slot].active = 1;
    audio->sounds[slot].status = FCAUDIO_STATUS_STOPPED;
    audio->sounds[slot].volume = 1.0f;
    audio->sounds[slot].isLooping = 0;
    audio->sounds[slot].playCursorSamples = 0;
    audio->sounds[slot].callback = NULL;
    audio->sounds[slot].userData = NULL;
    pthread_mutex_unlock(&audio->lock);

    *pID_Slot = (ptrdiff_t)slot;
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_Play(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].playCursorSamples = 0;
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_Stop(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_STOPPED;
        audio->sounds[audioId].playCursorSamples = 0;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_Pause(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PLAYING) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PAUSED;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_Resume(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PAUSED) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_SetVolume(FcAudio_ALSA_t* audio, ptrdiff_t audioId, float volume) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].volume = volume;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FcAudio_Error_t FcAudio_ALSA_SetLooping(FcAudio_ALSA_t* audio, ptrdiff_t audioId, int isLooping) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].isLooping = isLooping;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Status_t FcAudio_ALSA_GetStatus(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    FcAudio_Status_t status = FCAUDIO_STATUS_STOPPED;
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCAUDIO_STATUS_STOPPED;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) status = audio->sounds[audioId].status;
    pthread_mutex_unlock(&audio->lock);
    return status;
}

FCDEF FcAudio_Error_t FcAudio_ALSA_FreeAudio(FcAudio_ALSA_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        free(audio->sounds[audioId].buffer);
        audio->sounds[audioId].buffer = NULL;
        audio->sounds[audioId].active = 0;
        audio->sounds[audioId].status = FCAUDIO_STATUS_STOPPED;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF void* FcAudio_ALSA_MixerThread(void* param) {
    FcAudio_ALSA_t* audio = (FcAudio_ALSA_t*)param;

    while (1) {
        int i;
        int s;
        snd_pcm_sframes_t written;

        pthread_mutex_lock(&audio->lock);
        if (!audio->isRunning) {
            pthread_mutex_unlock(&audio->lock);
            break;
        }
        pthread_mutex_unlock(&audio->lock);

        memset(audio->mixBuffer, 0, FCAUDIO_ALSA_BUFFER_FRAMES * 2 * sizeof(short));

        pthread_mutex_lock(&audio->lock);

        for (i = 0; i < FCAUDIO_ALSA_BUFFER_FRAMES; ++i) {
            int leftChannel = 0;
            int rightChannel = 0;
            for (s = 0; s < FCAUDIO_MAX_SOUNDS; ++s) {
                FcAudio_ALSA_Sound_t* sound = &audio->sounds[s];
                if (sound->active && sound->status == FCAUDIO_STATUS_PLAYING) { 
                    DWORD cursor = sound->playCursorSamples * 2;
                    leftChannel += (int)(sound->buffer[cursor] * sound->volume);
                    rightChannel += (int)(sound->buffer[cursor + 1] * sound->volume);
                    sound->playCursorSamples++;
                    if (sound->playCursorSamples >= sound->bufferSizeSamples) {
                        if (sound->isLooping) { 
                            sound->playCursorSamples = 0;
                        } else { 
                            sound->status = FCAUDIO_STATUS_STOPPED;
                            sound->playCursorSamples = 0;
                            if (sound->callback) { 
                                sound->callback(s, sound->userData); 
                            } 
                        } 
                    } 
                } 
            }
            if (leftChannel > 32767) leftChannel = 32767;
            if (leftChannel < -32768) leftChannel = -32768;
            if (rightChannel > 32767) rightChannel = 32767;
            if (rightChannel < -32768) rightChannel = -32768;
            audio->mixBuffer[i * 2] = (short)leftChannel;
            audio->mixBuffer[i * 2 + 1] = (short)rightChannel;
        }
        pthread_mutex_unlock(&audio->lock);

        written = snd_pcm_writei(audio->pcmHandle, audio->mixBuffer, FCAUDIO_ALSA_BUFFER_FRAMES);
        
        if (written == -EPIPE) {
            snd_pcm_prepare(audio->pcmHandle);
        }
    }
    return NULL;
}
#endif
#endif