#ifndef FCWINDOW_FCCONFIG_H
#define FCWINDOW_FCCONFIG_H

#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
#include <cstdlib>
#include <cstring>
#else
#include <stdlib.h>
#include <string.h>
#endif
#include <errno.h>
#include <locale.h>

#define FCDEF static inline

#ifdef __ANDROID__
typedef char _TCHAR;
#endif

#ifdef __ANDROID__
#define APIENTRYP *
#endif


#define FCWINDOWSAFECALL(Error, FunctionPtr, Error_Code) do { \
    if (!(FunctionPtr)) { \
        (Error) = (Error_Code); \
        goto gError; \
    } \
} while(0)

#define FCWINDOWSAFECALLF(Error, FunctionCall) do { \
    (Error) = (FunctionCall); \
    if (Error) { \
        goto gError; \
    } \
} while(0)

#define FCWINDOWSAFECALLOK(Error, FunctionCall, Error_Code) do { \
    if (FunctionCall) { \
        (Error) = (Error_Code); \
        goto gError; \
    } \
} while(0)

#define FCWINDOWSAFECALLFNULLERROR(mResult, FunctionCall) do { \
    (mResult) = (FunctionCall); \
    if ((mResult) == NULL) { \
        goto gError; \
    } \
} while(0)

#define FCWINDOW_ASSIGN_SAFE(mResult, FunctionCall, Error, Error_Code) do { \
    (mResult) = (FunctionCall); \
    if (!(mResult)) { \
        (Error) = (Error_Code); \
        goto gError; \
    } \
} while(0)


#endif //FCWINDOW_FCCONFIG_H
