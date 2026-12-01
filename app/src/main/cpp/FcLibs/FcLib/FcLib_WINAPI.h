#if defined(_WIN32) || defined(__CYGWIN__)
#ifndef __FCLIB_WINAPI_H__
#define __FCLIB_WINAPI_H__

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN 1
#endif

#include <Windows.h>

typedef HMODULE FcLib_t;

typedef union {
  FARPROC f_i_v;
  void (*f_v_v)(void);
} FcLib_Func_u;

#endif //__FCLIB_WINAPI_H__
#endif
