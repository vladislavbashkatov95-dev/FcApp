#include "FcAlgo_ProducerConsumer.h"

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
DWORD __stdcall FcAlgo_ThreadConsumer(void* thread) {
#elif defined(linux) || defined(__linux__)
#include <unistd.h>
#define Sleep(ms) usleep((ms) * 1000)
void* FcAlgo_ThreadConsumer(void* thread) {
#endif

    FcAlgo_ProducerConsumer_t* mThread = (FcAlgo_ProducerConsumer_t*)thread;
    FcAlgo_ProducerConsumer_Data_t value;
    FcAlgo_ProducerConsumer_Data_t callback = { 0 };
    size_t mError = 0;
    size_t mReadIdx;
#if defined(_WIN32) || defined(_WIN64)
    DWORD mCodeError = 0;
#elif defined(linux) || defined(__linux__)
    void* mCodeError = NULL;
#endif

    while (1) {
        if (mError) {
            if (mThread->mErrorFunction) {
                if (mThread->mErrorFunction(mError, mThread->mFunctionData)) {
                    FcEvent_SetEvent(&mThread->mEvent_Producer);
#if defined(_WIN32) || defined(_WIN64)
                    mCodeError = (DWORD)mError;
#elif defined(linux) || defined(__linux__)
                    mCodeError = (void*)mError;
#endif
                    goto gExit;
                }
                mError = 0; 
            }
        }

        FcSemaphore_Dec(&mThread->mFull);

        FcMutex_Lock(&mThread->mMutex);
        mReadIdx = (size_t)(mThread->mOffset % QUEUE_SIZE);
        value = mThread->mQueue[mReadIdx];
        mThread->mQueue[mReadIdx].id = e_FcAlgo_callFunction_empty;
        mThread->mOffset++;
        callback = mThread->mCallbackFunction;
        FcMutex_Unlock(&mThread->mMutex);
        FcSemaphore_Inc(&mThread->mEmpty);

        switch (value.id) {
        case e_FcAlgo_callFunction_empty:
            break;
        case e_FcAlgo_exit:
            goto gExit;
        case e_FcAlgo_callFunction_fp:
            mError = ((size_t(*)(void*)) value.s0.v)(value.s1.v);
            break;
        case e_FcAlgo_callFunction_fpp:
            mError = ((size_t(*)(void*, void*)) value.s0.v)(value.s1.v, value.s2.v);
            break;
        case e_FcAlgo_callFunction_fup:
            mError = ((size_t(*)(unsigned, void*)) value.s0.v)(value.s1.u, value.s2.v);
            break;
        case e_FcAlgo_callFunction_fff:
            mError = ((size_t(*)(float, float)) value.s0.v)(value.s1.f, value.s2.f);
            break;
        case e_FcAlgo_callbackFunction_fp:
        case e_FcAlgo_callbackFunction_fpp:
        case e_FcAlgo_callbackFunction_fup:
        case e_FcAlgo_callbackFunction_fff:
            FcMutex_Lock(&mThread->mMutex);
            mThread->mCallbackFunction = value;
            callback = value;
            FcMutex_Unlock(&mThread->mMutex);
            break;
        }

        FcMutex_Lock(&mThread->mMutex);
        if (mThread->mOffset == mThread->i) {
            FcEvent_SetEvent(&mThread->mEvent_Producer);
        }
        FcMutex_Unlock(&mThread->mMutex);

        while (mThread->mOffset == mThread->i && callback.id && mError == 0 && !FcEvent_Signal(&mThread->mEvent_Consumer)) {
            switch (callback.id) {
            case e_FcAlgo_callbackFunction_fp:
                mError = ((size_t(*)(void*)) callback.s0.v)(callback.s1.v);
                break;
            case e_FcAlgo_callbackFunction_fpp:
                mError = ((size_t(*)(void*, void*)) callback.s0.v)(callback.s1.v, callback.s2.v);
                break;
            case e_FcAlgo_callbackFunction_fup:
                mError = ((size_t(*)(unsigned, void*)) callback.s0.v)(callback.s1.u, callback.s2.v);
                break;
            case e_FcAlgo_callbackFunction_fff:
                mError = ((size_t(*)(float, float)) callback.s0.v)(callback.s1.f, callback.s2.f);
                break;
            }
        }
        if (FcEvent_Signal(&mThread->mEvent_Consumer)) {
            FcEvent_SetEvent(&mThread->mEvent_Producer);
        }
    }

gExit:
    return mCodeError;
}
