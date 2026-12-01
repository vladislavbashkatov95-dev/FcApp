#ifndef __FCLIB_ERRORS_H__
#define __FCLIB_ERRORS_H__

#include <stdbool.h>
#include <stdio.h>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif

FCLIBDEF bool FcLib_getLastError(char pError[], size_t length,
                                 const char *mFile, const char *pFunc,
                                 const char *pFailedFunc, int line) {
#if defined(linux) || defined(__linux__)
  const char *mInfo = dlerror();
  snprintf(pError, length,
           "File : %s\nLine : %d\nCurrent function : %s()\nFailed function "
           ": %s()\nError message : %s\n",
           mFile, line, pFunc, pFailedFunc, mInfo);
#elif defined(_WIN32) || defined(_WIN64)
  DWORD mError;
  LPSTR mInfo = NULL;
  mError = GetLastError();
  if (!FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER |
                          FORMAT_MESSAGE_FROM_SYSTEM,
                      0, mError, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                      (LPSTR)&mInfo, 0, NULL))
    return false;
  sprintf_s(pError, length,
            "File : %s\nLine : %d\nCurrent function : %s()\nFailed function "
            ": %s()\nError message : %s\n",
            mFile, line, pFunc, pFailedFunc, mInfo);
  OutputDebugStringA(pError);
  LocalFree(mInfo);
#else
#error Not Supported
#endif
  return true;
}

#endif //__FCLIB_ERRORS_H__
