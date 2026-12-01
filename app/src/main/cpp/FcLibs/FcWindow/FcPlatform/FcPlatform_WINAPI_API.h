#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCPLATFORM_WINAPI_API_H__
#define __FCPLATFORM_WINAPI_API_H__

#define UNICODE 1

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif 

#include <windows.h>

#define FCWINDOWGL_REGISTER_CLASS TEXT("FCWINDOWGL")

#endif //__FCPLATFORM_WINAPI_API_H__
#endif // WIN32
