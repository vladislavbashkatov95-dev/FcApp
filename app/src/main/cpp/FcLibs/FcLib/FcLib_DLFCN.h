#if defined(linux) || defined(__linux__)
#ifndef __FCLIB_DLFCN_H__
#define __FCLIB_DLFCN_H__

#include <dlfcn.h>
#include <stdio.h>

typedef char TCHAR;
typedef void *FcLib_t;

typedef union {
  void (*f_v_v)(void);
} FcLib_Func_u;

#endif //__FCLIB_DLFCN_H__
#endif
