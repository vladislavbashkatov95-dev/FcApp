#ifndef __FCLIB_H__
#define __FCLIB_H__

#define FCLIBDEF static inline

#include "FcLib/FcLib_DLFCN.h"
#include "FcLib/FcLib_Errors.h"
#include "FcLib/FcLib_WINAPI.h"

FCLIBDEF FcLib_t FcLib(const TCHAR *pName);

FCLIBDEF FcLib_Func_u FcLib_function(FcLib_t lib, const char *pName);

FCLIBDEF void FcLib_free(FcLib_t lib);

FCLIBDEF bool FcLib_getLastError(char pError[], size_t length,
                                 const char *mFile, const char *pFunc,
                                 const char *pFailedFunc, int line);

#include "FcLib/FcLib_DLFCN_Definition.h"
#include "FcLib/FcLib_WINAPI_Definition.h"

#undef TCHAR
#undef FCLIBDEF

#endif //__FCLIB_H__
