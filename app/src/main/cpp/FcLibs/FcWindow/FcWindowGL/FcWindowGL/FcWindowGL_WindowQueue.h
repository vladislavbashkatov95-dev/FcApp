#ifndef __FCWINDOWGL_WINDOWQUEUE_H__
#define __FCWINDOWGL_WINDOWQUEUE_H__

#include "../../FcWindow/FcWindow_config.h"
#include "FcWindow/FcError.h"
#include "FcWindow/FcAlgo_ProducerConsumer.h"

typedef enum {
    FCWINDOW_WINDOWQUEUE_NONE,
    FCWINDOW_WINDOWQUEUE_INITWINDOW,
    FCWINDOW_WINDOWQUEUE_RESIZEWINDOW,

}FcWindow_WindowQueue_e;

typedef struct _FcWindowGL_WindowQueue_t {
    uintptr_t						i;
    size_t                          mOffset;
    const FcError_t                 mErrorStatus;
    FcWindow_WindowQueue_e 	        mQueueType[QUEUE_SIZE];
    FcAlgo_ProducerConsumer_Data_t 	mQueue[QUEUE_SIZE];
}FcWindowGL_WindowQueue_t;

FCDEF FcError_t FcWindowGL_WindowQueue(FcWindowGL_WindowQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_WindowQueue_free(FcWindowGL_WindowQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_WindowQueue_push(FcWindowGL_WindowQueue_t* pQueue, FcWindow_WindowQueue_e type, const FcAlgo_ProducerConsumer_Data_t* pData);
FCDEF FcWindow_WindowQueue_e FcWindowGL_WindowQueue_getCurrentType(FcWindowGL_WindowQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_WindowQueue_pop(FcWindowGL_WindowQueue_t* pQueue, FcWindow_WindowQueue_e* type, FcAlgo_ProducerConsumer_Data_t* pData);

FCDEF FcError_t FcWindowGL_WindowQueue(FcWindowGL_WindowQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCWINDOWSAFECALL(mError, pQueue, FCWINDOW_ERROR_PARAMETER_0);
    memset(pQueue, 0, sizeof(*pQueue));
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_WindowQueue_free(FcWindowGL_WindowQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCWINDOWSAFECALL(mError, pQueue, FCWINDOW_ERROR_PARAMETER_0);
    FCWINDOWSAFECALLOK(mError, pQueue->mErrorStatus, pQueue->mErrorStatus);
    memset(pQueue, 0, sizeof(*pQueue));
    return mError;
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_WindowQueue_push(FcWindowGL_WindowQueue_t* pQueue, FcWindow_WindowQueue_e type, const FcAlgo_ProducerConsumer_Data_t* pData) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCWINDOWSAFECALL(mError, pQueue, FCWINDOW_ERROR_PARAMETER_0);
    FCWINDOWSAFECALL(mError, pData, FCWINDOW_ERROR_PARAMETER_1);
    FCWINDOWSAFECALLOK(mError, pQueue->mErrorStatus, pQueue->mErrorStatus);
    FCWINDOWSAFECALLOK(mError, pQueue->i >= QUEUE_SIZE, FCWINDOW_ERROR_WINDOW_QUEUE_FULL);
    pQueue->mOffset = pQueue->i ? pQueue->mOffset + 1 : 0;
    pQueue->mQueue[pQueue->mOffset] = *pData;
    pQueue->mQueueType[pQueue->mOffset] = type;
    pQueue->i++;
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_WindowQueue_pop(FcWindowGL_WindowQueue_t* pQueue, FcWindow_WindowQueue_e* pType, FcAlgo_ProducerConsumer_Data_t* pData) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCWINDOWSAFECALL(mError, pQueue, FCWINDOW_ERROR_PARAMETER_0);
    FCWINDOWSAFECALL(mError, pType, FCWINDOW_ERROR_PARAMETER_1);
    FCWINDOWSAFECALL(mError, pData, FCWINDOW_ERROR_PARAMETER_2);

    pQueue->i -= pQueue->i == 0 ? 0 : 1;
    *pData = pQueue->mQueue[pQueue->i];
    *pType = pQueue->mQueueType[pQueue->i];
    pQueue->mQueue[pQueue->i].id = e_FcAlgo_callFunction_empty;
    pQueue->mQueueType[pQueue->i] = FCWINDOW_WINDOWQUEUE_NONE;
    //pQueue->i = pQueue->i ? pQueue->i + 1 : 0;

gError:
    return mError;
}

FCDEF FcWindow_WindowQueue_e FcWindowGL_WindowQueue_getCurrentType(FcWindowGL_WindowQueue_t* pQueue) {
    return pQueue->i ? pQueue->mQueueType[pQueue->i - 1] : FCWINDOW_WINDOWQUEUE_NONE;
}

#endif //__FCWINDOWGL_WINDOWQUEUE_H__