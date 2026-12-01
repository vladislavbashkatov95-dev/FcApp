
#ifdef _WIN32
#ifndef _FCAUDIO_WASAPI_H_
#define _FCAUDIO_WASAPI_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#if defined(_MSC_VER) || defined(__clang__)
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "uuid.lib")
#endif

#ifdef FCAUDIO_IMPLEMENTATION
#ifdef __cplusplus
#define FCAUDIO_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
            extern "C" const GUID name = { l, w1, w2, { b1, b2,  b3,  b4,  b5,  b6,  b7,  b8 } }
#else
#define FCAUDIO_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
            const GUID name = { l, w1, w2, { b1, b2,  b3,  b4,  b5,  b6,  b7,  b8 } }
#endif
#else
#ifdef __cplusplus
#define FCAUDIO_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
            extern "C" const GUID name
#else
#define FCAUDIO_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
            extern const GUID name
#endif
#endif

FCAUDIO_GUID(CLSID_MMDeviceEnumerator, 0xbcde0395, 0xe52f, 0x467c, 0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e);
FCAUDIO_GUID(IID_IMMDeviceEnumerator, 0xa95664d2, 0x9614, 0x4f35, 0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6);
FCAUDIO_GUID(IID_IAudioClient, 0x1cb9ad4c, 0xdbfa, 0x4c32, 0xb1, 0x78, 0xc2, 0xf5, 0x68, 0xa7, 0x03, 0xb2);
FCAUDIO_GUID(IID_IAudioRenderClient, 0xf294acfc, 0x3146, 0x4483, 0xa7, 0xbf, 0xad, 0xdc, 0xa7, 0xc2, 0x60, 0xe2);

#include <audioclient.h>
#include <mmdeviceapi.h>

#define FCAUDIO_MAX_SOUNDS 32
#define FCAUDIO_BUFFER_SIZE 4096



typedef void (*FcAudio_Callback)(int audioId, void* userData);

typedef struct {
    int active;
    FcAudio_Status_t status;
    float volume;
    short* buffer;
    int isLooping;
    DWORD bufferSizeSamples;
    DWORD playCursorSamples;
    FcAudio_Callback callback;
    void* userData;
} FcAudio_Sound_t;

typedef struct {
    IMMDeviceEnumerator* enumerator;
    IMMDevice* device;
    IAudioClient* audioClient;
    IAudioRenderClient* renderClient;
    WAVEFORMATEX waveFormat;
    FcAudio_Sound_t sounds[FCAUDIO_MAX_SOUNDS];
    HANDLE threadHandle;
    CRITICAL_SECTION lock;
    int isRunning;
} FcAudio_WASAPI_t;


FCDEF FcAudio_Error_t FcAudio_WASAPI_Init(FcAudio_WASAPI_t* audio);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Shutdown(FcAudio_WASAPI_t* audio);
FCDEF FcAudio_Error_t FcAudio_WASAPI_LoadAudio(FcAudio_WASAPI_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Play(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Stop(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Pause(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Resume(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_SetVolume(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, float volume);
FCDEF FcAudio_Status_t FcAudio_WASAPI_GetStatus(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_FreeAudio(FcAudio_WASAPI_t* pAudio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_SetCallback(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, FcAudio_Callback callback, void* userData);
FCDEF float FcAudio_WASAPI_GetPlaybackPosition(FcAudio_WASAPI_t* audio, ptrdiff_t audioId);
FCDEF FcAudio_Error_t FcAudio_WASAPI_SetLooping(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, int isLooping);
FCDEF FcAudio_Error_t FcAudio_WASAPI_Update(FcAudio_WASAPI_t* audio);

FCDEF DWORD WINAPI FcAudio_MixerThread(LPVOID param);

#ifdef FCAUDIO_IMPLEMENTATION

FCDEF FcError_t FcAudio_WASAPI_Init(FcAudio_WASAPI_t* audio) {
    HRESULT hr;
    REFERENCE_TIME duration;
    WAVEFORMATEX* mixFormat;

    if (!audio) {
        return FCERROR_AUDIO_SYSTEM;
    }

    duration = 10000000; 
    mixFormat = NULL;

    InitializeCriticalSection(&audio->lock);
    memset(audio->sounds, 0, sizeof(audio->sounds));

    hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(hr) && hr != RPC_E_CHANGED_MODE) {
        goto gError;
    }

#ifdef __cplusplus
    hr = CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void**)&audio->enumerator);
#else
    hr = CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void**)&audio->enumerator);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

#ifdef __cplusplus
    hr = audio->enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &audio->device);
#else
    hr = audio->enumerator->lpVtbl->GetDefaultAudioEndpoint(audio->enumerator, eRender, eConsole, &audio->device);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

#ifdef __cplusplus
    hr = audio->device->Activate(IID_IAudioClient, CLSCTX_ALL, NULL, (void**)&audio->audioClient);
#else
    hr = audio->device->lpVtbl->Activate(audio->device, &IID_IAudioClient, CLSCTX_ALL, NULL, (void**)&audio->audioClient);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

#ifdef __cplusplus
    hr = audio->audioClient->GetMixFormat(&mixFormat);
#else
    hr = audio->audioClient->lpVtbl->GetMixFormat(audio->audioClient, &mixFormat);
#endif

    audio->waveFormat.wFormatTag = WAVE_FORMAT_PCM;
    audio->waveFormat.nChannels = 2;
    audio->waveFormat.wBitsPerSample = 16; 

    if (SUCCEEDED(hr) && mixFormat != NULL) {
        audio->waveFormat.nSamplesPerSec = mixFormat->nSamplesPerSec;
        CoTaskMemFree(mixFormat);
    }
    else {
        audio->waveFormat.nSamplesPerSec = 44100;
    }

    audio->waveFormat.nBlockAlign = (audio->waveFormat.nChannels * audio->waveFormat.wBitsPerSample) / 8;
    audio->waveFormat.nAvgBytesPerSec = audio->waveFormat.nSamplesPerSec * audio->waveFormat.nBlockAlign;
    audio->waveFormat.cbSize = 0;

#ifdef __cplusplus
    hr = audio->audioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, duration, 0, &audio->waveFormat, NULL);
#else
    hr = audio->audioClient->lpVtbl->Initialize(audio->audioClient, AUDCLNT_SHAREMODE_SHARED, 0, duration, 0, &audio->waveFormat, NULL);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

#ifdef __cplusplus
    hr = audio->audioClient->GetService(IID_IAudioRenderClient, (void**)&audio->renderClient);
#else
    hr = audio->audioClient->lpVtbl->GetService(audio->audioClient, &IID_IAudioRenderClient, (void**)&audio->renderClient);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

#ifdef __cplusplus
    hr = audio->audioClient->Start();
#else
    hr = audio->audioClient->lpVtbl->Start(audio->audioClient);
#endif
    if (FAILED(hr)) {
        goto gError;
    }

    audio->isRunning = 1;
    audio->threadHandle = CreateThread(NULL, 0, FcAudio_MixerThread, audio, 0, NULL);
    if (!audio->threadHandle) {
        hr = E_OUTOFMEMORY; 
        goto gError;
    }

    return FCERROR_AUDIO_NOERROR;

gError:
#ifdef __cplusplus
    if (audio->renderClient) audio->renderClient->Release();
    if (audio->audioClient)  audio->audioClient->Release();
    if (audio->device)       audio->device->Release();
    if (audio->enumerator)   audio->enumerator->Release();
#else
    if (audio->renderClient) audio->renderClient->lpVtbl->Release(audio->renderClient);
    if (audio->audioClient)  audio->audioClient->lpVtbl->Release(audio->audioClient);
    if (audio->device)       audio->device->lpVtbl->Release(audio->device);
    if (audio->enumerator)   audio->enumerator->lpVtbl->Release(audio->enumerator);
#endif

    audio->renderClient = NULL;
    audio->audioClient = NULL;
    audio->device = NULL;
    audio->enumerator = NULL;

    DeleteCriticalSection(&audio->lock);
    CoUninitialize();

    switch (hr) {
    case E_INVALIDARG:
        return FCERROR_AUDIO_INVALID_PARAM;

    case E_OUTOFMEMORY:
        return FCERROR_AUDIO_MEMORY_ALLOC;

    case ((HRESULT)0x800401F0L): 
        return FCERROR_AUDIO_INIT_FAILED;

    case ((HRESULT)0x80070043L):
        return FCERROR_AUDIO_FILE_NOT_FOUND;

    case ((HRESULT)0x88890008L): 
        return FCERROR_AUDIO_INVALID_FORMAT;

    case ((HRESULT)0x88890001L): 
        return FCERROR_AUDIO_INIT_FAILED;

    default:
        return FCERROR_AUDIO_INIT_FAILED;
    }
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_FreeAudio(FcAudio_WASAPI_t* pAudio, ptrdiff_t audioId) {
    if (!pAudio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS)
        return FCERROR_AUDIO_INVALID_ID;
    EnterCriticalSection(&pAudio->lock);
    if (pAudio->sounds[audioId].active) {
        free(pAudio->sounds[audioId].buffer);
        pAudio->sounds[audioId].buffer = NULL;
        pAudio->sounds[audioId].active = 0;
        pAudio->sounds[audioId].status = FCAUDIO_STATUS_STOPPED;
    }
    LeaveCriticalSection(&pAudio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcError_t FcAudio_WASAPI_Shutdown(FcAudio_WASAPI_t* audio) {
    ptrdiff_t i;
    if (!audio) return FCERROR_AUDIO_SYSTEM;

    EnterCriticalSection(&audio->lock);
    audio->isRunning = 0;
    LeaveCriticalSection(&audio->lock);

    if (audio->threadHandle) {
        WaitForSingleObject(audio->threadHandle, INFINITE);
        CloseHandle(audio->threadHandle);
        audio->threadHandle = NULL;
    }

#ifdef __cplusplus
    if (audio->audioClient)  audio->audioClient->Stop();
    if (audio->renderClient) audio->renderClient->Release();
    if (audio->audioClient)  audio->audioClient->Release();
    if (audio->device)       audio->device->Release();
    if (audio->enumerator)   audio->enumerator->Release();
#else
    if (audio->audioClient)  audio->audioClient->lpVtbl->Stop(audio->audioClient);
    if (audio->renderClient) audio->renderClient->lpVtbl->Release(audio->renderClient);
    if (audio->audioClient)  audio->audioClient->lpVtbl->Release(audio->audioClient);
    if (audio->device)       audio->device->lpVtbl->Release(audio->device);
    if (audio->enumerator)   audio->enumerator->lpVtbl->Release(audio->enumerator);
#endif

    audio->renderClient = NULL;
    audio->audioClient = NULL;
    audio->device = NULL;
    audio->enumerator = NULL;

    for (i = 0; i < FCAUDIO_MAX_SOUNDS; ++i) {
        FcAudio_WASAPI_FreeAudio(audio, i);
    }

    DeleteCriticalSection(&audio->lock);
    CoUninitialize();

    return FCERROR_AUDIO_NOERROR;
}


FCDEF FcAudio_Error_t FcAudio_WASAPI_SetLooping(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, int isLooping) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS)
        return FCERROR_AUDIO_INVALID_ID;
    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].isLooping = isLooping;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcError_t FcAudio_WASAPI_LoadAudio(FcAudio_WASAPI_t* audio, ptrdiff_t* pID_Slot, const _TCHAR* filepath) {
    int slot;
    int i;
    FcAudio_WAV_t* pWav;
    FcError_t mError;
    DWORD targetSampleRate;

    DWORD srcSamples;
    DWORD dstSamples;
    size_t dstDataSize;
    short* dstBuffer;
    int isMono;

    if (!audio || !filepath || !pID_Slot) {
        return FCERROR_AUDIO_SYSTEM;
    }

    slot = -1;
    pWav = NULL;
    targetSampleRate = audio->waveFormat.nSamplesPerSec;

    EnterCriticalSection(&audio->lock);
    for (i = 0; i < FCAUDIO_MAX_SOUNDS; ++i) {
        if (!audio->sounds[i].active) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        LeaveCriticalSection(&audio->lock);
        return FCERROR_AUDIO_LOAD_FAILED;
    }
    LeaveCriticalSection(&audio->lock);

    mError = FcAudio_WAV(&pWav, filepath);
    if (mError != FCERROR_AUDIO_NOERROR) {
        return mError;
    }

    if (/*pWav->wBitsPerSample != 16 ||*/ (pWav->nChannels != 1 && pWav->nChannels != 2)) {
        FcAudio_WAV_free(&pWav);
        return FCERROR_AUDIO_INVALID_FORMAT;
    }

    isMono = (pWav->nChannels == 1);

    srcSamples = (DWORD)(pWav->mDataSize / pWav->nBlockAlign);

    if (pWav->nSamplesPerSec != targetSampleRate) {
        dstSamples = (DWORD)(((double)srcSamples * targetSampleRate) / pWav->nSamplesPerSec);
    }
    else {
        dstSamples = srcSamples;
    }

    dstDataSize = dstSamples * 4;
    dstBuffer = (short*)malloc(dstDataSize);
    if (!dstBuffer) {
        FcAudio_WAV_free(&pWav);
        return FCERROR_AUDIO_MEMORY_ALLOC;
    }

    for (i = 0; i < (int)dstSamples; ++i) {
        double srcIndexFloat = ((double)i * pWav->nSamplesPerSec) / targetSampleRate;
        int srcIndex1 = (int)srcIndexFloat;
        int srcIndex2 = srcIndex1 + 1;
        double t = srcIndexFloat - srcIndex1;

        if (srcIndex2 >= (int)srcSamples) {
            srcIndex2 = srcIndex1;
        }

        if (isMono) {
            short sample1 = ((short*)pWav->mData)[srcIndex1];
            short sample2 = ((short*)pWav->mData)[srcIndex2];
            short finalSample = (short)((1.0 - t) * sample1 + t * sample2);

            dstBuffer[i * 2 + 0] = finalSample; 
            dstBuffer[i * 2 + 1] = finalSample; 
        }
        else {
            short* srcPtr = (short*)pWav->mData;
            dstBuffer[i * 2 + 0] = (short)((1.0 - t) * srcPtr[srcIndex1 * 2 + 0] + t * srcPtr[srcIndex2 * 2 + 0]);
            dstBuffer[i * 2 + 1] = (short)((1.0 - t) * srcPtr[srcIndex1 * 2 + 1] + t * srcPtr[srcIndex2 * 2 + 1]); 
        }
    }

    EnterCriticalSection(&audio->lock);
    audio->sounds[slot].bufferSizeSamples = dstSamples;
    audio->sounds[slot].buffer = dstBuffer;

    FcAudio_WAV_free(&pWav);

    audio->sounds[slot].active = 1;
    audio->sounds[slot].status = FCAUDIO_STATUS_STOPPED;
    audio->sounds[slot].volume = 1.0f;
    audio->sounds[slot].isLooping = 0;
    audio->sounds[slot].playCursorSamples = 0;
    audio->sounds[slot].callback = NULL;
    audio->sounds[slot].userData = NULL;

    LeaveCriticalSection(&audio->lock);

    *pID_Slot = (ptrdiff_t)slot;
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_Play(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS)
        return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].playCursorSamples = 0;
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_Stop(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_STOPPED;
        audio->sounds[audioId].playCursorSamples = 0;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_Pause(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PLAYING) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PAUSED;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_Resume(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].status == FCAUDIO_STATUS_PAUSED) {
        audio->sounds[audioId].status = FCAUDIO_STATUS_PLAYING;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_SetVolume(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, float volume) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) {
        audio->sounds[audioId].volume = volume;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF FcAudio_Status_t FcAudio_WASAPI_GetStatus(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    FcAudio_Status_t status = FCAUDIO_STATUS_STOPPED;
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return FCAUDIO_STATUS_STOPPED;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) {
        status = audio->sounds[audioId].status;
    }
    LeaveCriticalSection(&audio->lock);
    return status;
}


FCDEF FcAudio_Error_t FcAudio_WASAPI_SetCallback(FcAudio_WASAPI_t* audio, ptrdiff_t audioId, FcAudio_Callback callback, void* userData) {
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) return FCERROR_AUDIO_INVALID_ID;

    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active) { 
        audio->sounds[audioId].callback = callback;
        audio->sounds[audioId].userData = userData;
    }
    LeaveCriticalSection(&audio->lock);
    return FCERROR_AUDIO_NOERROR;
}

FCDEF float FcAudio_WASAPI_GetPlaybackPosition(FcAudio_WASAPI_t* audio, ptrdiff_t audioId) {
    float pos = 0.0f;
    if (!audio || audioId < 0 || audioId >= FCAUDIO_MAX_SOUNDS) 
        return 0.0f;
    EnterCriticalSection(&audio->lock);
    if (audio->sounds[audioId].active && audio->sounds[audioId].bufferSizeSamples > 0) {
        pos = (float)audio->sounds[audioId].playCursorSamples / audio->sounds[audioId].bufferSizeSamples;
    }
    LeaveCriticalSection(&audio->lock);
    return pos; 
}

FCDEF FcAudio_Error_t FcAudio_WASAPI_Update(FcAudio_WASAPI_t audio) {
    (void)audio;
    return FCERROR_AUDIO_NOERROR;
}

FCDEF DWORD WINAPI FcAudio_MixerThread(LPVOID param) {
    FcAudio_WASAPI_t* audio = (FcAudio_WASAPI_t*)param;
    UINT32 bufferFrameCount = 0;
    UINT32 numFramesPadding = 0;
    UINT32 numFramesAvailable = 0;
    BYTE* pData = NULL;
    HRESULT hr;

#ifdef __cplusplus
    audio->audioClient->GetBufferSize(&bufferFrameCount);
#else
    audio->audioClient->lpVtbl->GetBufferSize(audio->audioClient, &bufferFrameCount);
#endif

    while (1) {
        EnterCriticalSection(&audio->lock);
        if (!audio->isRunning) {
            LeaveCriticalSection(&audio->lock);
            break;
        }
        LeaveCriticalSection(&audio->lock);

        Sleep(10);

#ifdef __cplusplus
        hr = audio->audioClient->GetCurrentPadding(&numFramesPadding);
#else
        hr = audio->audioClient->lpVtbl->GetCurrentPadding(audio->audioClient, &numFramesPadding);
#endif
        if (FAILED(hr)) continue;

        numFramesAvailable = bufferFrameCount - numFramesPadding;
        if (numFramesAvailable == 0) continue;

#ifdef __cplusplus
        hr = audio->renderClient->GetBuffer(numFramesAvailable, &pData);
#else
        hr = audio->renderClient->lpVtbl->GetBuffer(audio->renderClient, numFramesAvailable, &pData);
#endif
        if (SUCCEEDED(hr)) {
            short* mixBuffer = (short*)pData;
            UINT32 i;
            int s;

            memset(mixBuffer, 0, numFramesAvailable * 2 * sizeof(short));

            EnterCriticalSection(&audio->lock);
            for (i = 0; i < numFramesAvailable; ++i) {
                int leftChannel = 0;
                int rightChannel = 0;

                for (s = 0; s < FCAUDIO_MAX_SOUNDS; ++s) {
                    FcAudio_Sound_t* sound = &audio->sounds[s];
                    if (sound->active && sound->status == FCAUDIO_STATUS_PLAYING) {
                        DWORD cursor = sound->playCursorSamples * 2;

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
                                    sound->callback((int)s, sound->userData);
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
            LeaveCriticalSection(&audio->lock);

#ifdef __cplusplus
            audio->renderClient->ReleaseBuffer(numFramesAvailable, 0);
#else
            audio->renderClient->lpVtbl->ReleaseBuffer(audio->renderClient, numFramesAvailable, 0);
#endif
        }
    }

    return 0;
}

#endif /* FCAUDIO_IMPLEMENTATION */
#endif
#endif