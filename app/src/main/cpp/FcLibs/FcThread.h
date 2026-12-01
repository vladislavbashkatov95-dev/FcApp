#ifndef __FCTHREAD_H__
#define __FCTHREAD_H__

#include "FcThread/FcThread_Error.h"

#include "FcThread/FcThread_PTHREAD.h"
#include "FcThread/FcThread_WINAPI.h"

#define FCTHREADDEF static inline

FCTHREADDEF BOOL FcThread_getLastError(FcError_t error, TCHAR pError[],
                                       size_t length, const TCHAR *mFile,
                                       const TCHAR *pFunc,
                                       const TCHAR *pFailedFunc, int line);

FCTHREADDEF FcError_t FcThread(FcThread_t *pThread, const FcThread_settings_t *pSetting);
FCTHREADDEF FcError_t FcThread_join(const FcThread_t *pThread);
FCTHREADDEF size_t FcThread_getId(const FcThread_t *pThread);

#if defined(_WIN32) || defined(WIN32)
FCTHREADDEF FcError_t FcThread_getExitCode(const FcThread_t *pThread, DWORD *pCode);
#endif

FCTHREADDEF size_t FcThread_getCurrentId();
FCTHREADDEF BOOL FcThread_running(const FcThread_t *pThread, size_t* pExitCode);

FCTHREADDEF FcError_t FcMutex(FcMutex_t *pMutex);
FCTHREADDEF FcError_t FcMutex_Lock(FcMutex_t *pMutex);
FCTHREADDEF FcError_t FcMutex_Unlock(FcMutex_t *pMutex);
FCTHREADDEF FcError_t FcMutex_Free(FcMutex_t *pMutex);

FCTHREADDEF FcError_t FcSemaphore(FcSemaphore_t *pSemaphore, unsigned int initCounter);
FCTHREADDEF FcError_t FcSemaphore_Dec(FcSemaphore_t *pSemaphore);
FCTHREADDEF FcError_t FcSemaphore_Inc(FcSemaphore_t *pSemaphore);
FCTHREADDEF BOOL             FcSemaphore_Signal(FcSemaphore_t *pSemaphore);
FCTHREADDEF FcError_t FcSemaphore_Free(FcSemaphore_t *pSemaphore);
FCTHREADDEF FcError_t FcSemaphoreN(FcSemaphore_t *pSemaphore, const TCHAR *name, unsigned int initCounter);
FCTHREADDEF FcError_t FcSemaphoreN_Free(FcSemaphore_t *pSemaphore);

FCTHREADDEF FcError_t    FcEvent(FcEvent_t* pEvent, const TCHAR* pName);
FCTHREADDEF BOOL                FcEvent_Signal(FcEvent_t* pEvent);
FCTHREADDEF BOOL                FcEvent_Signal_wait(FcEvent_t* pEvent);
FCTHREADDEF FcError_t    FcEvent_SetEvent(FcEvent_t* pEvent);
FCTHREADDEF FcError_t    FcEvent_ResetEvent(FcEvent_t* pEvent);
FCTHREADDEF FcError_t    FcEvent_Free(FcEvent_t* pEvent);

//FCTHREADDEF FcError_t    FcTimer(FcTimer_t* pTimer, size_t msec, PTIMERAPCROUTINE pFunction, void* pData);
//FCTHREADDEF FcError_t    FcTimer_free(FcTimer_t* pTimer);

#include "FcThread/FcThread_PTHREAD_Definition.h"
#include "FcThread/FcThread_WINAPI_Definition.h"

#undef FCTHREADDEF

#endif //__FCTHREAD_H__
