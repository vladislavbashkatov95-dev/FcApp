#ifndef __FCGL_DRAWQUEUE_H__
#define __FCGL_DRAWQUEUE_H__

#include "FcThread.h"
#include "FcWindow/FcConfig.h"
#include "FcWindow/FcAlgo_ProducerConsumer.h"
#include "FcWindow/FcError.h"

typedef struct _FcGL_DrawQueue_t {
    FcWindow_Error_t            mErrorStatus;
    FcAlgo_ProducerConsumer_t   mDrawQueue;
}FcGL_DrawQueue_t;

FCDEF FcWindow_Error_t FcGL_DrawQueue(FcGL_DrawQueue_t* pQueue);
FCDEF FcWindow_Error_t FcGL_DrawQueue_free(FcGL_DrawQueue_t* pQueue);
FCDEF FcWindow_Error_t FcGL_DrawQueue_push(FcGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData);

FCDEF FcWindow_Error_t FcGL_DrawQueue(FcGL_DrawQueue_t* pQueue) {
    FcThread_Error_t mErrorThread;
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    mErrorThread = FcAlgo_ProducerConsumer(&pQueue->mDrawQueue);
    mError = FcWindow_Error_Thread(mErrorThread);
    if (mError) goto gError;
gError:
    if (pQueue)
        if (mError)
            pQueue->mErrorStatus = mError;
    return mError;
}

FCDEF FcWindow_Error_t FcGL_DrawQueue_free(FcGL_DrawQueue_t* pQueue) {
    FcThread_Error_t mErrorThread;
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    mErrorThread = FcAlgo_ProducerConsumer_freeLock(&pQueue->mDrawQueue);

    mError = FcWindow_Error_Thread(mErrorThread);
    if (mError) goto gError;

    memset(pQueue, 0, sizeof(*pQueue));
    return mError;
gError:
    if (pQueue)
        if (mError)
            pQueue->mErrorStatus = mError;
    return mError;
}

FCDEF FcWindow_Error_t FcGL_DrawQueue_push(FcGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData) {
    FcThread_Error_t mErrorThread;
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue ||
        NULL == pData) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    mErrorThread = FcAlgo_ProducerConsumer_push(&pQueue->mDrawQueue, *pData);
    mError = FcWindow_Error_Thread(mErrorThread);
    if (mError) goto gError;
    return mError;
gError:
    if (pQueue)
        if (mError)
            pQueue->mErrorStatus = mError;
    return mError;
}


#endif //__FCGL_DRAWQUEUE_H__
