#ifndef __FCWINDOWGL_H__
#define __FCWINDOWGL_H__

#include "FcWindow//FcError.h"
#include "FcWindow/FcGL/FcGL.h"
#include "FcWindow/FcWindow/FcWindow_config.h"
#include "../FcWindowGL_Android/FcWindowGL_Android.h"
#include "../FcWindowGL_WINAPI/FcWindowGL_WINAPI.h"
#include "../FcWindowGL_X11/FcWindowGL_X11.h"
#include "FcWindow/FcAlgo_ProducerConsumer.h"

typedef struct FcWindowGL_t {
#if defined(__gnu_linux__)
	FcWindowGL_X11_t mX11;
#elif defined(_WIN32) 
	FcWindowGL_WINAPI_t mWINAPI;
#elif defined(__ANDROID__)
	FcWindowGL_Android_t mWindowAndroid;
#else
#error This OS is not supported!
#endif
	size_t							mFPS;
	time_t							mClock;
#ifdef _WIN32
	LARGE_INTEGER					mLastTime;
#elif defined(__APPLE__) || defined(__linux__)
    struct timespec mLastTime;
#endif
	double 							mLastTimeSec;	
	float							mDeltaTime;
}FcWindowGL_t;

//typedef void(APIENTRYP PFNFCWINDOWGLDRAWCALLBACKPROC)(FcWindowGL_t* pWindow, void* data);
//typedef void(APIENTRYP PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC)(FcWindowGL_t* pWindow, void* data);

#if defined(__gnu_linux__)
typedef void*(APIENTRYP PFNFCWINDOWGLDRAWCALLBACKPROC)(FcWindowGL_X11_t* pWindow, void* data0, void* data1, void* data2);
typedef void*(APIENTRYP PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC)(FcWindowGL_X11_t* pWindow, void* data);
#endif

FCDEF double FcWindowGL_getTimeSec(FcWindowGL_t* pWindow);
FCDEF FcError_t FcWindowGL_setTitle(FcWindowGL_t* pWindow, const TCHAR* pText);
FCDEF FcError_t FcWindowGL_setTitleC(FcWindowGL_t* pWindow, const char* pText);
FCDEF FcError_t FcWindowGL(FcPlatform_t* pPlatform, FcWindowGL_t* pWindow, FcWindow_config_t* pConfig);
FCDEF FcError_t FcWindowGL_show(FcWindowGL_t* pWindow);
FCDEF FcError_t FcWindowGL_dispatch(FcWindowGL_t* pWindow);
FCDEF FcError_t FcWindowGL_free(FcWindowGL_t* pWindow);
FCDEF FcError_t FcWindowGL_fullscreen(FcWindowGL_t* pWindow);
FCDEF const FcPlatform_GL_t* FcWindowGL_getPlatform_GL(FcWindowGL_t* pWindow);

FCDEF FcError_t FcWindowGL_hideCursor(FcWindowGL_t *pWindow);
FCDEF FcError_t FcWindowGL_setCursorPosition(FcWindowGL_t *pWindow, size_t x, size_t y);

FCDEF FcError_t FcWindowGL_GraphicsQueue_setErrorFunction(FcWindowGL_t* pWindow, PFNFCALGOPRODUCERCONSUMERERRORPROC pFunction, void* data);
FCDEF FcError_t FcWindowGL_GraphicsQueue_push(FcWindowGL_t* pWindow, PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC pFunction, void* data);
FCDEF FcError_t FcWindowGL_GraphicsQueue_pushCallback(FcWindowGL_t* pWindow, PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC pFunction, void* data);
FCDEF void FcWindowGL_setDraw(FcWindowGL_t* pWindow, PFNFCWINDOWGLDRAWCALLBACKPROC pCallback, void* data_0, void* data_1, void* data_2);

FCDEF FcError_t FcWindowGL_GraphicsQueue_Callback_free(FcWindowGL_t* pWindow);

FCDEF void FcWindowGL_setCallbackResizeWindow(FcWindowGL_t* pWindow, void (*callbackResizeWindow)(unsigned int width, unsigned int height, void* data_0, void* data_1), void* data_0, void* data_1);
FCDEF void FcWindowGL_setCallbackKeyboard(FcWindowGL_t* pWindow, void (*callbackKeyboard)(unsigned int keyCode, unsigned int keyEvent, void* data_1, void* data_2), void* data_0, void* data_1);
FCDEF void FcWindowGL_setCallbackMouse(FcWindowGL_t* pWindow, void* (*callbackMouse)(unsigned int x, unsigned int y, unsigned int mouseKeyCode, void* data_0), void* data_0);

//FCDEF FcError_t FcWindowGL_WindowQueue_push(FcWindowGL_t* pWindow, FcWindow_WindowQueue_e type, PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC pFunction, void* data);


#endif //__FCWINDOWGL_H__
