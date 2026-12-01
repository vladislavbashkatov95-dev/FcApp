#if defined(_WIN32) || defined(WIN32)
#ifndef FCTHREAD_WINAPI_H
#define FCTHREAD_WINAPI_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#define SEM_VALUE_MAX 32767

typedef HANDLE FcMutex_t;
typedef HANDLE FcEvent_t;
typedef HANDLE FcSemaphore_t;
typedef HANDLE FcTimer_t;

typedef struct {
  DWORD threadId;
  HANDLE threadHandle;
} FcThread_t;

typedef struct {
  LPTHREAD_START_ROUTINE f;
  void *arg;
} FcThread_settings_t;

#define WM_USER_CALL_FUNCTION_THREAD WM_USER + 1

#endif
#endif
