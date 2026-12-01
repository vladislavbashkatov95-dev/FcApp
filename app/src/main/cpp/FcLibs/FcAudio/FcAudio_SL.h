
#ifdef ANDROID
#ifndef _FCAUDIO_SL_H_
#define _FCAUDIO_SL_H_

#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>

#define FCAUDIO_MAX_SOUNDS 32
#define FCAUDIO_SL_BUFFER_FRAMES 512 


typedef void (*FcAudio_Callback)(int audioId, void* userData);

typedef struct {
    int active;
    FcAudio_Status_t status;
    float volume;
    short* buffer;
    int isLooping;
    ptrdiff_t bufferSizeSamples;
    ptrdiff_t playCursorSamples;
    FcAudio_Callback callback;
    void* userData;
} FcAudio_SL_Sound_t;

typedef struct {
    SLObjectItf engineObject;
    SLEngineItf engineEngine;
    SLObjectItf outputMixObject;

    SLObjectItf bqPlayerObject;
    SLPlayItf bqPlayerPlay;
    SLAndroidSimpleBufferQueueItf bqPlayerBufferQueue;

    short* slBuffers[2];
    int currentBufferIndex;

    FcAudio_SL_Sound_t sounds[FCAUDIO_MAX_SOUNDS];
    pthread_t threadHandle;
    pthread_mutex_t lock;
    int isRunning;

    pthread_cond_t cond;
    int bufferRequestCount;
} FcAudio_SL_t;

FCDEF void FcAudio_SL_BufferQueueCallback(SLAndroidSimpleBufferQueueItf bq, void* context);
FCDEF void* FcAudio_SL_MixerThread(void* param);
FCDEF FcAudio_Error_t FcAudio_SL_FreeAudio(FcAudio_SL_t* audio, ptrdiff_t audioId);


FCDEF FcAudio_Error_t FcAudio_SL_Init(FcAudio_SL_t* audio) {
    SLresult result;
    SLDataSource audioSrc;
    SLDataLocator_AndroidSimpleBufferQueue loc_bufq;
    SLDataFormat_PCM format_pcm;
    SLDataSink audioSnk;
    SLDataLocator_OutputMix loc_outmix;

    SLInterfaceID ids[1];
    SLboolean req[1];

    if (!audio) return FCERROR_AUDIO_SYSTEM;

    memset(audio, 0, sizeof(FcAudio_SL_t));
    pthread_mutex_init(&audio->lock, NULL);
    pthread_cond_init(&audio->cond, NULL);

    result = slCreateEngine(&audio->engineObject, 0, NULL, 0, NULL, NULL);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->engineObject)->Realize(audio->engineObject, SL_BOOLEAN_FALSE);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->engineObject)->GetInterface(audio->engineObject, SL_IID_ENGINE, &audio->engineEngine);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->engineEngine)->CreateOutputMix(audio->engineEngine, &audio->outputMixObject, 0, NULL, NULL);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->outputMixObject)->Realize(audio->outputMixObject, SL_BOOLEAN_FALSE);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    loc_bufq.locatorType = SL_DATALOCATOR_ANDROIDSIMPLEBUFFERQUEUE;
    loc_bufq.numBuffers = 2; 

    format_pcm.formatType = SL_DATAFORMAT_PCM;
    format_pcm.numChannels = 2;
    format_pcm.samplesPerSec = SL_SAMPLINGRATE_44_1;
    format_pcm.bitsPerSample = SL_PCMSAMPLEFORMAT_FIXED_16;
    format_pcm.containerSize = SL_PCMSAMPLEFORMAT_FIXED_16;
    format_pcm.channelMask = SL_SPEAKER_FRONT_LEFT | SL_SPEAKER_FRONT_RIGHT;
    format_pcm.endianness = SL_BYTEORDER_LITTLEENDIAN;

    audioSrc.pLocator = &loc_bufq;
    audioSrc.pFormat = &format_pcm;

    loc_outmix.locatorType = SL_DATALOCATOR_OUTPUTMIX;
    loc_outmix.outputMix = audio->outputMixObject;
    audioSnk.pLocator = &loc_outmix;
    audioSnk.pFormat = NULL;

    ids[0] = SL_IID_ANDROIDSIMPLEBUFFERQUEUE;
    req[0] = SL_BOOLEAN_TRUE;

    result = (*audio->engineEngine)->CreateAudioPlayer(audio->engineEngine, &audio->bqPlayerObject, &audioSrc, &audioSnk, 1, ids, req);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->bqPlayerObject)->Realize(audio->bqPlayerObject, SL_BOOLEAN_FALSE);
    if (SL_RESULT_SUCCESS != result) return FCERROR_AUDIO_INIT_FAILED;

    result = (*audio->bqPlayerObject)->GetInterface(audio->bqPlayerObject, SL_IID_PLAY, &audio->bqPlayerPlay);
    result = (*audio->bqPlayerObject)->GetInterface(audio->bqPlayerObject, SL_IID_ANDROIDSIMPLEBUFFERQUEUE, &audio->bqPlayerBufferQueue);

    result = (*audio->bqPlayerBufferQueue)->RegisterCallback(audio->bqPlayerBufferQueue, FcAudio_SL_BufferQueueCallback, audio);

    audio->slBuffers[0] = (short*)malloc(FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));
    audio->slBuffers[1] = (short*)malloc(FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));
    memset(audio->slBuffers[0], 0, FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));
    memset(audio->slBuffers[1], 0, FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));

    (*audio->bqPlayerPlay)->SetPlayState(audio->bqPlayerPlay, SL_PLAYSTATE_PLAYING);

    (*audio->bqPlayerBufferQueue)->Enqueue(audio->bqPlayerBufferQueue, audio->slBuffers[0], FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));

    audio->isRunning = 1;
    audio->bufferRequestCount = 1;
    pthread_create(&audio->threadHandle, NULL, FcAudio_SL_MixerThread, audio);

    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_Shutdown(FcAudio_SL_t* audio) {
    int i;
    if (!audio) return FCERROR_AUDIO_SYSTEM;

    pthread_mutex_lock(&audio->lock);
    audio->isRunning = 0;
    pthread_cond_signal(&audio->cond);
    pthread_mutex_unlock(&audio->lock);

    pthread_join(audio->threadHandle, NULL);

    if (audio->bqPlayerPlay) {
        (*audio->bqPlayerPlay)->SetPlayState(audio->bqPlayerPlay, SL_PLAYSTATE_STOPPED);
    }

    if (audio->bqPlayerObject) (*audio->bqPlayerObject)->Destroy(audio->bqPlayerObject);
    if (audio->outputMixObject) (*audio->outputMixObject)->Destroy(audio->outputMixObject);
    if (audio->engineObject) (*audio->engineObject)->Destroy(audio->engineObject);

    free(audio->slBuffers[0]);
    free(audio->slBuffers[1]);

    for (i = 0; i < FCAUDIO_MAX_SOUNDS; ++i) {
        FcAudio_SL_FreeAudio(audio, i);
    }

    pthread_mutex_destroy(&audio->lock);
    pthread_cond_destroy(&audio->cond);

    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_SetLooping(FcAudio_SL_t* audio, ptrdiff_t audioId, int isLooping) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].isLooping = isLooping;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_LoadAudio(FcAudio_SL_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath) {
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
    audio->sounds[slot].bufferSizeSamples = (ptrdiff_t)(pWav->mDataSize / pWav->nBlockAlign);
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
    audio->sounds[slot].playCursorSamples = 0;
    audio->sounds[slot].callback = NULL;
    audio->sounds[slot].userData = NULL;
    audio->sounds[slot].isLooping = 0;
    pthread_mutex_unlock(&audio->lock);

    *pID_Slot = (ptrdiff_t)slot;
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_Play(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].playCursorSamples = 0;
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_Stop(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_STOPPED;
        audio->sounds[audioId].playCursorSamples = 0;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_SL_Pause(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PLAYING) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PAUSED;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR; 
}

FCDEF FcAudio_Error_t FcAudio_SL_Resume(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PAUSED) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR; 
}

FCDEF FcAudio_Error_t FcAudio_SL_SetVolume(FcAudio_SL_t* audio, ptrdiff_t audioId, float volume) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) { 
        audio->sounds[audioId].volume = volume;
    }
    pthread_mutex_unlock(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Status_t FcAudio_SL_GetStatus(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    FcAudio_Status_t status = FCAUDIO_STATUS_STOPPED;
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCAUDIO_STATUS_STOPPED;
    pthread_mutex_lock(&audio->lock);
    if (audio->sounds[audioId].active) 
        status = audio->sounds[audioId].status;
    pthread_mutex_unlock(&audio->lock);
    return status; 
}

FCDEF FcAudio_Error_t FcAudio_SL_FreeAudio(FcAudio_SL_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;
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

FCDEF void FcAudio_SL_BufferQueueCallback(SLAndroidSimpleBufferQueueItf bq, void* context) {
    FcAudio_SL_t* audio = (FcAudio_SL_t*)context;
    (void)bq;
    pthread_mutex_lock(&audio->lock);
    audio->bufferRequestCount++;
    pthread_cond_signal(&audio->cond);
    pthread_mutex_unlock(&audio->lock);
}

FCDEF void* FcAudio_SL_MixerThread(void* param) {
    FcAudio_SL_t* audio = (FcAudio_SL_t*)param;
    while (1) {
        pthread_mutex_lock(&audio->lock);
        while (audio->isRunning && audio->bufferRequestCount == 0) { 
            pthread_cond_wait(&audio->cond, &audio->lock);
        }
        if (!audio->isRunning) { 
            pthread_mutex_unlock(&audio->lock);
            break;
        }
        audio->bufferRequestCount--;
        pthread_mutex_unlock(&audio->lock);
        
        short* mixBuffer = audio->slBuffers[audio->currentBufferIndex];
        int i;
        int s;
        
        memset(mixBuffer, 0, FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));
        pthread_mutex_lock(&audio->lock);
        for (i = 0; i < FCAUDIO_SL_BUFFER_FRAMES; ++i) { 
            int leftChannel = 0;
            int rightChannel = 0;
            for (s = 0; s < FCAUDIO_MAX_SOUNDS; ++s) {
                FcAudio_SL_Sound_t* sound = &audio->sounds[s];
                if (sound->active && sound->status == FCAUDIO_STATUS_PLAYING) {
                    ptrdiff_t cursor = sound->playCursorSamples * 2;
                    leftChannel += (int)(sound->buffer[cursor] * sound->volume);
                    rightChannel += (int)(sound->buffer[cursor + 1] * sound->volume);


                    sound->playCursorSamples++;
                    if (sound->playCursorSamples >= sound->bufferSizeSamples) {
                        if (sound->isLooping) {
                            sound->playCursorSamples = 0;
                        }
                        else {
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
            mixBuffer[i * 2] = (short)leftChannel;
            mixBuffer[i * 2 + 1] = (short)rightChannel;
        }
        pthread_mutex_unlock(&audio->lock);
        (*audio->bqPlayerBufferQueue)->Enqueue(audio->bqPlayerBufferQueue, mixBuffer, FCAUDIO_SL_BUFFER_FRAMES * 2 * sizeof(short));
        
        audio->currentBufferIndex = 1 - audio->currentBufferIndex;
    }
    return NULL;
}

#endif //_FCAUDIO_SL_H_
#endif //ANDROID