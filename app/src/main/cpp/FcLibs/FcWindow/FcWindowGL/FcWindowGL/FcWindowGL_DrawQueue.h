#ifndef __FCWINDOWGL_DRAWQUEUE_H__
#define __FCWINDOWGL_DRAWQUEUE_H__

#include "../../FcWindow/FcWindow_config.h"
#include "FcWindow/FcError.h"
#include "FcWindow/FcAlgo_ProducerConsumer.h"

typedef struct _FcWindowGL_DrawQueue_t {
    FcError_t                 mErrorStatus;
    FcAlgo_ProducerConsumer_t       mDrawQueue;
}FcWindowGL_DrawQueue_t;

FCDEF FcError_t FcWindowGL_DrawQueue(FcWindowGL_DrawQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_DrawQueue_Queue_free(FcWindowGL_DrawQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_DrawQueue_free(FcWindowGL_DrawQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_DrawQueue_push(FcWindowGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData);
FCDEF FcError_t FcWindowGL_DrawQueue_sync(FcWindowGL_DrawQueue_t* pQueue);
FCDEF FcError_t FcWindowGL_DrawQueue_setErrorFunction(FcWindowGL_DrawQueue_t* pQueue, PFNFCALGOPRODUCERCONSUMERERRORPROC pErrorFunction,void* pData);
FCDEF FcError_t FcWindowGL_DrawQueue_Callback_init(FcWindowGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData);
FCDEF FcError_t FcWindowGL_DrawQueue_Callback_free(FcWindowGL_DrawQueue_t* pQueue);

FCDEF FcError_t FcWindowGL_DrawQueue(FcWindowGL_DrawQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    mError = FcAlgo_ProducerConsumer(&pQueue->mDrawQueue);
    if (mError) {
        goto gError;
    }
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_Queue_free(FcWindowGL_DrawQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    mError = FcAlgo_ProducerConsumer_Queue_free(&pQueue->mDrawQueue);
    if (mError) {
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_free(FcWindowGL_DrawQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    //if (pQueue->mDrawQueue.mThread.threadHandle) {
        mError = FcAlgo_ProducerConsumer_freeLock(&pQueue->mDrawQueue);
        if (mError) {
            goto gError;
        }
    //}
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    memset(pQueue, 0, sizeof(*pQueue));
    return mError;
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_push(FcWindowGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue ||
        NULL == pData) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    //if (pQueue->mDrawQueue.mThread.threadHandle) {
        mError = FcAlgo_ProducerConsumer_push(&pQueue->mDrawQueue, *pData);
        if (mError) {
            goto gError;
        }
    //}
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_sync(FcWindowGL_DrawQueue_t* pQueue){
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue){
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }

    mError = FcAlgo_ProducerConsumer_sync(&pQueue->mDrawQueue);
    if (mError) {
        goto gError;
    }

gError:
return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_setErrorFunction(FcWindowGL_DrawQueue_t* pQueue, PFNFCALGOPRODUCERCONSUMERERRORPROC pErrorFunction, void* pData) {

    FcError_t mError = FCWINDOW_ERROR_NOERROR;

    if (NULL == pQueue ||
        NULL == pErrorFunction ||
        NULL == pData) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    mError = FcAlgo_ProducerConsumer_setErrorFunction(&pQueue->mDrawQueue, pErrorFunction, pData);
    if (mError) {
        goto gError;
    }

gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_DrawQueue_Callback_free(FcWindowGL_DrawQueue_t* pQueue) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    mError = FcAlgo_ProducerConsumer_Callback_free(&pQueue->mDrawQueue);
    if (mError) {
        goto gError;
    }
    if (!mError && pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
    }
gError:
    return mError;
}
FCDEF FcError_t FcWindowGL_DrawQueue_Callback_init(FcWindowGL_DrawQueue_t* pQueue, const FcAlgo_ProducerConsumer_Data_t* pData) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (NULL == pQueue ||
        NULL == pData) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
    if (pQueue->mErrorStatus) {
        mError = pQueue->mErrorStatus;
        goto gError;
    }
    mError = FcAlgo_ProducerConsumer_Callback_init(&pQueue->mDrawQueue, *pData);
    if (mError) {
        goto gError;
    }
gError:
    return mError;
}


#endif //__FCWINDOWGL_DRAWQUEUE_H__