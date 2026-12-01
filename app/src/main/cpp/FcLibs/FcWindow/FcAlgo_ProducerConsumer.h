#ifndef FCWINDOW_FCALGO_PRODUCERCONSUMER_H
#define FCWINDOW_FCALGO_PRODUCERCONSUMER_H

#include "FcThread.h"
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif
#if  defined(WIN32) || defined(_WIN32) || defined(_WIN64)
	extern DWORD __stdcall FcAlgo_ThreadConsumer(void* pData);
#elif (__linux__)
	extern void* FcAlgo_ThreadConsumer(void* pData);
#endif
#ifdef __cplusplus
}
#endif

#define QUEUE_SIZE 64

typedef int (*PFNFCALGOPRODUCERCONSUMERERRORPROC)(size_t mError, void* pData);

enum FcAlgo_ProducerConsumer_type_e {
	e_FcAlgo_callFunction_empty,
	e_FcAlgo_exit,
	e_FcAlgo_callFunction_fp,
	e_FcAlgo_callFunction_fpp,
	e_FcAlgo_callFunction_fup,
	e_FcAlgo_callFunction_fff,

	e_FcAlgo_callbackFunction_fp,
	e_FcAlgo_callbackFunction_fpp,
	e_FcAlgo_callbackFunction_fup,
	e_FcAlgo_callbackFunction_fff
};

typedef union FcAlgo_ProducerConsumer_Data_Type_t {
	size_t(*p)();
	size_t(*p_v)(void*);
	size_t(*p_vv)(void*, void*);

	void*		v;
	float 		f;
	unsigned 	u;
} FcAlgo_ProducerConsumer_Data_Type_t;

typedef struct FcAlgo_ProducerConsumer_Data_t {
	uintptr_t id;
	union FcAlgo_ProducerConsumer_Data_Type_t s0;
	union FcAlgo_ProducerConsumer_Data_Type_t s1;
	union FcAlgo_ProducerConsumer_Data_Type_t s2;
} FcAlgo_ProducerConsumer_Data_t;

typedef struct FcAlgo_ProducerConsumer_t {
	uintptr_t							i;
	uintptr_t							mOffset;
	FcThread_t									mThread;
	FcMutex_t									mMutex;
	FcEvent_t									mEvent_Producer;
	FcEvent_t									mEvent_Consumer;
	FcSemaphore_t								mFull;
	FcSemaphore_t								mEmpty;
	FcAlgo_ProducerConsumer_Data_t 		mCallbackFunction;
	FcAlgo_ProducerConsumer_Data_t 		mQueue[QUEUE_SIZE];
	PFNFCALGOPRODUCERCONSUMERERRORPROC			mErrorFunction;
	void* mFunctionData;
} FcAlgo_ProducerConsumer_t;

static inline FcError_t FcAlgo_ProducerConsumer(FcAlgo_ProducerConsumer_t* pThread);
static inline FcError_t FcAlgo_ProducerConsumer_freeLock(FcAlgo_ProducerConsumer_t* pThread);
static inline FcError_t FcAlgo_ProducerConsumer_push(FcAlgo_ProducerConsumer_t* pThread, FcAlgo_ProducerConsumer_Data_t value);
static inline FcError_t FcAlgo_ProducerConsumer_push_piuuu(FcAlgo_ProducerConsumer_t* pThread, uintptr_t id,
	FcAlgo_ProducerConsumer_Data_Type_t s0,
	FcAlgo_ProducerConsumer_Data_Type_t s1,
	FcAlgo_ProducerConsumer_Data_Type_t s2);
static inline FcError_t FcAlgo_ProducerConsumer_setErrorFunction(FcAlgo_ProducerConsumer_t* pThread, PFNFCALGOPRODUCERCONSUMERERRORPROC pErrorFunction, void* pFunctionData);
static inline FcError_t FcAlgo_ProducerConsumer_Queue_free(FcAlgo_ProducerConsumer_t* pThread);
static inline FcError_t FcAlgo_ProducerConsumer_Callback_free(FcAlgo_ProducerConsumer_t* pThread);
static inline FcError_t FcAlgo_ProducerConsumer_Callback_init(FcAlgo_ProducerConsumer_t* pThread, FcAlgo_ProducerConsumer_Data_t value);

static inline FcError_t FcAlgo_ProducerConsumer(FcAlgo_ProducerConsumer_t* pThread) {
	FcError_t mError;
	FcThread_settings_t mSettings = { FcAlgo_ThreadConsumer, pThread };
	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;
	memset(pThread, 0, sizeof(FcAlgo_ProducerConsumer_t));
	mError = FcMutex(&pThread->mMutex);
	if (mError) goto gError;
	mError = FcSemaphore(&pThread->mFull, 0);
	if (mError) goto gError;
	mError = FcSemaphore(&pThread->mEmpty, QUEUE_SIZE);
	if (mError) goto gError;
	mError = FcEvent(&pThread->mEvent_Producer, TEXT(""));
	if (mError) goto gError;
	mError = FcEvent(&pThread->mEvent_Consumer, TEXT(""));
	if (mError) goto gError;
	mError = FcThread(&pThread->mThread, &mSettings);

gError:
	return mError;
}

static inline FcError_t FcAlgo_ProducerConsumer_freeLock(FcAlgo_ProducerConsumer_t* pThread) {
	FcError_t mError = FCTHREAD_ERROR_NOERROR;
	FcError_t localError;
	FcAlgo_ProducerConsumer_Data_t mData = { e_FcAlgo_exit, {0}, {0}, {0} };
	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;
	mError = FcAlgo_ProducerConsumer_push(pThread, mData);
	if (mError) goto gError;
	mError = FcThread_join(&pThread->mThread);
	if (mError) goto gError;
gError:
	localError = FcMutex_Free(&pThread->mMutex);
	if (localError && !mError) mError = localError;
	localError = FcSemaphore_Free(&pThread->mFull);
	if (localError && !mError) mError = localError;
	localError = FcSemaphore_Free(&pThread->mEmpty);
	if (localError && !mError) mError = localError;
	localError = FcEvent_Free(&pThread->mEvent_Producer);
	if (localError && !mError) mError = localError;
	localError = FcEvent_Free(&pThread->mEvent_Consumer);
	if (localError && !mError) mError = localError;
	FcThread_close(&pThread->mThread);
	memset(pThread, 0, sizeof(*pThread));
	return mError;
}


static inline FcError_t FcAlgo_ProducerConsumer_sync(FcAlgo_ProducerConsumer_t* pThread) {
	BOOL mEmpty;
	FcError_t mError = FCTHREAD_ERROR_NOERROR;
	if (!pThread) mError = FCTHREAD_ERROR_INVALID_ARGUMENT;
	if (mError) goto gError;
	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) goto gError;
	mEmpty = (pThread->mOffset == pThread->i);
	if (!mEmpty) {
		mError = FcEvent_ResetEvent(&pThread->mEvent_Producer);
		if (mError) {
			FcMutex_Unlock(&pThread->mMutex);
			goto gError;
		}
	}
	mError = FcMutex_Unlock(&pThread->mMutex);
	if (mError) goto gError;
	if (!mEmpty) {
		if (FcThread_running(&pThread->mThread, &mError));
			FcEvent_Signal_wait(&pThread->mEvent_Producer);
	}
gError:
	return mError;
}

static inline FcError_t FcAlgo_ProducerConsumer_push(FcAlgo_ProducerConsumer_t* pThread, FcAlgo_ProducerConsumer_Data_t value) {
	FcError_t mError;
	size_t i;
	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;
	mError = FcSemaphore_Dec(&pThread->mEmpty);
	if (mError) goto gError;
	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) {
		FcSemaphore_Inc(&pThread->mEmpty); 
		goto gError;
	}
	i = (size_t)(pThread->i % QUEUE_SIZE);
	pThread->mQueue[i] = value;
	pThread->i++;
	mError = FcMutex_Unlock(&pThread->mMutex);
	if (mError) goto gError;
	mError = FcSemaphore_Inc(&pThread->mFull);

gError:
	return mError;
}


static inline FcError_t FcAlgo_ProducerConsumer_push_piuuu(
	FcAlgo_ProducerConsumer_t* pThread,
	uintptr_t id,
	FcAlgo_ProducerConsumer_Data_Type_t s0,
	FcAlgo_ProducerConsumer_Data_Type_t s1,
	FcAlgo_ProducerConsumer_Data_Type_t s2
) {
	FcAlgo_ProducerConsumer_Data_t value;
	value.id = id;
	value.s0 = s0;
	value.s1 = s1;
	value.s2 = s2;
	return FcAlgo_ProducerConsumer_push(pThread, value);
}


static inline FcError_t FcAlgo_ProducerConsumer_Queue_free(FcAlgo_ProducerConsumer_t* pThread) {
	FcError_t mError;
	FcAlgo_ProducerConsumer_Data_t mEmptyData;

	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;

	mEmptyData.id = e_FcAlgo_callFunction_empty;
	mEmptyData.s0.v = NULL;
	mEmptyData.s1.v = NULL;
	mEmptyData.s2.v = NULL;

	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) return mError;

	for (size_t idx = 0; idx < QUEUE_SIZE; idx++) {
		if (pThread->mQueue[idx].id != e_FcAlgo_exit) {
			pThread->mQueue[idx] = mEmptyData;
		}
	}

	pThread->mCallbackFunction.id = 0;
	pThread->mCallbackFunction.s0.v = NULL;
	pThread->mCallbackFunction.s1.v = NULL;
	pThread->mCallbackFunction.s2.v = NULL;

	mError = FcMutex_Unlock(&pThread->mMutex);

	return mError;
}


static inline FcError_t FcAlgo_ProducerConsumer_Callback_free(FcAlgo_ProducerConsumer_t* pThread) {
	FcError_t mError = FCTHREAD_ERROR_NOERROR;
	FcAlgo_ProducerConsumer_Data_t emptyValue = { e_FcAlgo_callFunction_empty, {NULL}, {NULL}, {NULL} };

	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;

	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) return mError;

	pThread->mCallbackFunction.id = 0;
	pThread->mCallbackFunction.s0.v = NULL;
	pThread->mCallbackFunction.s1.v = NULL;
	pThread->mCallbackFunction.s2.v = NULL;

	mError = FcMutex_Unlock(&pThread->mMutex);
	if (mError) return mError;

	mError = FcEvent_ResetEvent(&pThread->mEvent_Producer);
	if (mError) return mError;

	mError = FcEvent_SetEvent(&pThread->mEvent_Consumer);
	if (mError) return mError;


	mError = FcAlgo_ProducerConsumer_push(pThread, emptyValue);
	if (mError) return mError;

	if (FcEvent_Signal_wait(&pThread->mEvent_Producer)) {
		mError = FcEvent_ResetEvent(&pThread->mEvent_Producer);
		if (mError) return mError;
		mError = FcEvent_ResetEvent(&pThread->mEvent_Consumer);
		if (mError) return mError;
	}

	return mError;
}



static inline FcError_t FcAlgo_ProducerConsumer_Callback_init(FcAlgo_ProducerConsumer_t* pThread, FcAlgo_ProducerConsumer_Data_t value) {
	FcError_t mError = FCTHREAD_ERROR_NOERROR;
	if (!pThread) return FCTHREAD_ERROR_INVALID_ARGUMENT;
	mError = FcEvent_ResetEvent(&pThread->mEvent_Consumer);
	if (mError) goto gError;
	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) goto gError;
	pThread->mCallbackFunction.id = 0;
	pThread->mCallbackFunction.s0.v = NULL;
	pThread->mCallbackFunction.s1.v = NULL;
	pThread->mCallbackFunction.s2.v = NULL;
	mError = FcMutex_Unlock(&pThread->mMutex);
	if (mError) goto gError;
	mError = FcAlgo_ProducerConsumer_push(pThread, value);
	if (mError) goto gError;

gError:
	return mError;
}


static inline FcError_t FcAlgo_ProducerConsumer_setErrorFunction(FcAlgo_ProducerConsumer_t* pThread, PFNFCALGOPRODUCERCONSUMERERRORPROC pErrorFunction, void* pFunctionData) {
	FcError_t mError;
	mError = FcMutex_Lock(&pThread->mMutex);
	if (mError) goto gError;

	pThread->mErrorFunction = pErrorFunction;
	pThread->mFunctionData = pFunctionData;

	mError = FcMutex_Unlock(&pThread->mMutex);
	if (mError) goto gError;
gError:
	return mError;
}

#endif //FCWINDOW_FCALGO_PRODUCERCONSUMER_H
