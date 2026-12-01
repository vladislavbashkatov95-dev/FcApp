#ifndef _FCAUDIO_H_
#define _FCAUDIO_H_

#include "FcAudio/FcAudio_error.h"
#include "FcAudio/FcAudio_wav.h"

typedef enum {
    FCAUDIO_STATUS_STOPPED = 0,
    FCAUDIO_STATUS_PLAYING = 1,
    FCAUDIO_STATUS_PAUSED = 2,
    FCAUDIO_STATUS_INVALID = -1
} FcAudio_Status_e;

#include "FcAudio/FcAudio_WASAPI.h"
#include "FcAudio/FcAudio_ALSA.h"
#include "FcAudio/FcAudio_SL.h"

typedef union FcAudio_t{
#ifdef _WIN32
    FcAudio_WASAPI_t    mAudio;
#elif defined(ANDROID) || defined(__ANDROID__)
    FcAudio_SL_t        mAudio;
#elif __linux__
    FcAudio_ALSA_t      mAudio;
#endif
}FcAudio_t;

FCDEF FcAudio_Error_t FcAudio(FcAudio_t* audio);
FCDEF FcAudio_Error_t FcAudio_Shutdown(FcAudio_t* audio);
FCDEF FcAudio_Error_t FcAudio_LoadAudio(FcAudio_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath);
FCDEF FcAudio_Error_t FcAudio_Play(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_Stop(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_Pause(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_Resume(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_SetVolume(FcAudio_t* audio, ptrdiff_t audioId, float volume);
FCDEF FcAudio_Status_t FcAudio_GetStatus(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_Free(FcAudio_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_SetLooping(FcAudio_t* audio, ptrdiff_t audioId, int isLooping);


FCDEF FcAudio_Error_t FcAudio(FcAudio_t* audio) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Init(&audio->mAudio);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Init(&audio->mAudio);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Init(&audio->mAudio);
#else
    mError = FCERROR_AUDIO_SYSTEM; 
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_Shutdown(FcAudio_t* audio) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Shutdown(&audio->mAudio);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Shutdown(&audio->mAudio);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Shutdown(&audio->mAudio);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_LoadAudio(FcAudio_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath) {
    FcAudio_Error_t mError;
    if (audio == NULL || pID_Slot == NULL || filepath == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_LoadAudio(&audio->mAudio, pID_Slot, filepath);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_LoadAudio(&audio->mAudio, pID_Slot, filepath);
#elif defined(__linux__)
    mError = FcAudio_ALSA_LoadAudio(&audio->mAudio, pID_Slot, filepath);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_Play(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Play(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Play(&audio->mAudio, audioId);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Play(&audio->mAudio, audioId);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_Stop(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Stop(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Stop(&audio->mAudio, audioId);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Stop(&audio->mAudio, audioId);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_Pause(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Pause(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Pause(&audio->mAudio, audioId);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Pause(&audio->mAudio, audioId);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_Resume(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_Resume(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_Resume(&audio->mAudio, audioId);
#elif defined(__linux__)
    mError = FcAudio_ALSA_Resume(&audio->mAudio, audioId);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_SetVolume(FcAudio_t* audio, ptrdiff_t audioId, float volume) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }
    if (volume < 0.0f || volume > 1.0f) {
        return FCERROR_AUDIO_INVALID_VOLUME;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_SetVolume(&audio->mAudio, audioId, volume);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_SetVolume(&audio->mAudio, audioId, volume);
#elif defined(__linux__)
    mError = FcAudio_ALSA_SetVolume(&audio->mAudio, audioId, volume);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Status_t FcAudio_GetStatus(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Status_t mStatus;
    if (audio == NULL || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCAUDIO_STATUS_INVALID;
    }

#if defined(_WIN32)
    mStatus = FcAudio_WASAPI_GetStatus(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mStatus = FcAudio_SL_GetStatus(&audio->mAudio, audioId);
#elif defined(__linux__)
    mStatus = FcAudio_ALSA_GetStatus(&audio->mAudio, audioId);
#else
    mStatus = FCAUDIO_STATUS_INVALID;
#endif
    return mStatus;
}

FCDEF FcAudio_Error_t FcAudio_Free(FcAudio_t* audio, ptrdiff_t audioId) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_FreeAudio(&audio->mAudio, audioId);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_FreeAudio(&audio->mAudio, audioId);
#elif defined(__linux__)
    mError = FcAudio_ALSA_FreeAudio(&audio->mAudio, audioId);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}

FCDEF FcAudio_Error_t FcAudio_SetLooping(FcAudio_t* audio, ptrdiff_t audioId, int isLooping) {
    FcAudio_Error_t mError;
    if (audio == NULL) {
        return FCERROR_AUDIO_INVALID_PARAM;
    }
    if (audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) {
        return FCERROR_AUDIO_INVALID_ID;
    }

#if defined(_WIN32)
    mError = FcAudio_WASAPI_SetLooping(&audio->mAudio, audioId, isLooping);
#elif defined(ANDROID) || defined(__ANDROID__)
    mError = FcAudio_SL_SetLooping(&audio->mAudio, audioId, isLooping);
#elif defined(__linux__)
    mError = FcAudio_ALSA_SetLooping(&audio->mAudio, audioId, isLooping);
#else
    mError = FCERROR_AUDIO_SYSTEM;
#endif
    return mError;
}



#endif