#ifndef _FCNN_SETTING_H_
#define _FCNN_SETTING_H_

//#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

#define FCNNDEF static inline

#define FCNNSAFECALL(Error, FunctionPtr, Error_Code) do { \
    if (!(FunctionPtr)) { \
        (Error) = (Error_Code); \
        goto gError; \
    } \
} while(0)

#define FCNNSAFECALLF(Error, FunctionCall) do { \
    (Error) = (FunctionCall); \
    if (Error) { \
        goto gError; \
    } \
} while(0)

#define FCNNSAFE_ASSIGN(Result, Call, Error, Error_Code) do { \
    (Result) = (Call); \
    if (!(Result)) { \
        (Error) = (Error_Code); \
        goto gError; \
    } \
} while(0)

#define FCNN_GET_ACT_NAME(func_idx, array) \
    (((func_idx) < sizeof(array) / sizeof((array)[0]) && (array)[func_idx]) \
     ? (array)[func_idx] : "UNKNOWN")

#endif // _FCNN_SETTING_H_