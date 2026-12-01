#ifndef FCWINDOW_FCWINDOWGL_DEFINITION_H
#define FCWINDOW_FCWINDOWGL_DEFINITION_H

#include "../FcWindowGL_X11/FcWindowGL_X11_Definition.h"
#include "../FcWindowGL_WINAPI/FcWindowGL_WINAPI_Definition.h"
#include "../FcWindowGL_Android/FcWindowGL_Android_Definition.h"


FCDEF void FcWindowGL_openConsole() {

#if defined(_WIN32) || defined(_WIN64)
	AllocConsole();
	AttachConsole(GetCurrentProcessId());
	freopen("CON", "w", stdout);
	freopen("CON", "w", stderr);
#endif
}

FCDEF double FcWindowGL_getTimeSec(FcWindowGL_t* pWindow){
	return !pWindow ? 0 : pWindow->mLastTimeSec;
}

FCDEF FcError_t FcWindowGL(FcPlatform_t* pPlatform, FcWindowGL_t* pWindow, FcWindow_config_t* pConfig) {
	FcError_t mError;
	if (!pPlatform ||
		!pWindow ||
		!pConfig) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}

#if defined(__gnu_linux__)
	mError = FcWindowGL_X11(&pPlatform->mPlatform_X11, &pPlatform->mPlatform_GL, &pWindow->mX11, pConfig);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI(&pPlatform->mPlatform_WINAPI, &pPlatform->mPlatform_GL, &pWindow->mWINAPI, pConfig);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android(&pPlatform->mPlatform_Android, &pPlatform->mPlatform_GL, &pWindow->mWindowAndroid, pConfig);
#else
#error The OS is not supported!
#endif
	if (mError)
		goto gError;

gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_vSync_Enable(FcWindowGL_t* pWindow) {

#if defined(__gnu_linux__)
	return FcWindowGL_X11_vSync_Enable(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	return FcWindowGL_WINAPI_vSync_Enable(&pWindow->mWINAPI);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcError_t FcWindowGL_vSync_Disable(FcWindowGL_t* pWindow) {

#if  defined(__gnu_linux__)
	return FcWindowGL_X11_vSync_Disable(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	return FcWindowGL_WINAPI_vSync_Disable(&pWindow->mWINAPI);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcError_t FcWindowGL_hideCursor(FcWindowGL_t* pWindow) {

#if  defined(__gnu_linux__)
    return FcWindowGL_X11_hideCursor(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
    return FcWindowGL_WINAPI_hideCursor(&pWindow->mWINAPI);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcError_t FcWindowGL_setCursorPosition(FcWindowGL_t *pWindow, size_t x, size_t y) {

#if defined(__gnu_linux__)
    return FcWindowGL_X11_setCursorPosition(&pWindow->mX11, x, y);
#elif defined(_WIN32) || defined(_WIN64)
    return FcWindowGL_WINAPI_setCursorPosition(&pWindow->mWINAPI, x, y);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

FCDEF size_t FcWindowGL_getMouse_X(FcWindowGL_t* pWindow) {
#if defined(__gnu_linux__)
	return FcWindowGL_getMouse_X_X11(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	return FcWindowGL_getMouse_X_WINAPI(&pWindow->mWINAPI);

#elif defined(__ANDROID__)
#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

FCDEF size_t FcWindowGL_getMouse_Y(FcWindowGL_t* pWindow) {
#if  defined(__gnu_linux__)
	return FcWindowGL_getMouse_Y_X11(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	return FcWindowGL_getMouse_Y_WINAPI(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
#else
#error The OS is not supported!
#endif
    return FCWINDOW_ERROR_NOERROR;
}

//FCDEF size_t FcWindowGL_getMouse_State(FcWindowGL_t* pWindow) {
//#if  defined(__gnu_linux__)
//	return FcWindowGL_getMouse_State_X11(&pWindow->mX11);
//#elif defined(_WIN32) || defined(_WIN64)
//	return FcWindowGL_getMouse_State_WINAPI(&pWindow->mWINAPI);
//#elif defined(__ANDROID__)
//	return FcWindowGL_getMouse_State_Android(&pWindow->mWindowAndroid);
//#else
//#error The OS is not supported!
//#endif
//    return FCWINDOW_ERROR_NOERROR;
//}

FCDEF const FcPlatform_GL_t* FcWindowGL_getPlatform_GL(FcWindowGL_t* pWindow){
	const FcPlatform_GL_t* mPlatform = NULL;
	if (!pWindow)
		mPlatform = NULL;
	else
#if  defined(__gnu_linux__)
		mPlatform = FcWindowGL_X11_getPlatform_GL(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
		mPlatform = FcWindowGL_WINAPI_getPlatform_GL(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
        mPlatform = FcWindowGL_Android_getPlatform_GL(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mPlatform;
}

FCDEF FcError_t FcWindowGL_setTitle(FcWindowGL_t* pWindow, const TCHAR* pText) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_setTitle(&pWindow->mX11, pText);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_setTitle(&pWindow->mWINAPI, pText);
#elif defined(__ANDROID__)
#else 
#error This OS is not supported!
#endif
gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_setTitleC(FcWindowGL_t* pWindow, const char* pText) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_setTitle(&pWindow->mX11, pText);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_setTitleC(&pWindow->mWINAPI, pText);
#elif defined(__ANDROID__)
#else 
#error This OS is not supported!
#endif
gError:
	return mError;
}


FCDEF size_t FcWindowGL_getWidth(FcWindowGL_t* pWindow) {
	size_t mWidth = 0;
	if (!pWindow)
		return 0;
#if defined(__gnu_linux__)
	mWidth = FcWindowGL_X11_getWidth(&pWindow->mX11);
#elif defined (_WIN32) || defined(_WIN64)
	mWidth = FcWindowGL_WINAPI_getWidth(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
	mWidth = FcWindowGL_Android_getWidth(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mWidth;
}

FCDEF size_t FcWindowGL_getWindowDPI(FcWindowGL_t* pWindow) {
	size_t mDPI = 0;
	if (!pWindow)
		return 0;
#if defined(__gnu_linux__)
	mDPI = FcWindowGL_X11_getWindowDPI(&pWindow->mX11);
#elif defined (_WIN32) || defined(_WIN64)
	mDPI = FcWindowGL_WINAPI_getWindowDPI(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
#else
#error The OS is not supported!
#endif
	return mDPI;
}

FCDEF size_t FcWindowGL_getHeight(FcWindowGL_t* pWindow) {
	size_t mHeight = 0;
	if (!pWindow)
		return 0;
#if defined(__gnu_linux__)
	mHeight = FcWindowGL_X11_getHeight(&pWindow->mX11);
#elif defined (_WIN32) || defined(_WIN64)
	mHeight = FcWindowGL_WINAPI_getHeight(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
	mHeight = FcWindowGL_Android_getHeight(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mHeight;
}

FCDEF size_t FcWindowGL_getClientWidth(FcWindowGL_t* pWindow) {
	size_t mWidth = 0;
	if (!pWindow) 
		return mWidth;
#if defined(__gnu_linux__)
	mWidth = FcWindowGL_X11_getClientWidth(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mWidth = FcWindowGL_WINAPI_getClientWidth(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
	mWidth = FcWindowGL_Android_getClientWidth(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mWidth;
}

FCDEF size_t FcWindowGL_getClientHeight(FcWindowGL_t* pWindow) {
	size_t mHeight = 0;
	if (!pWindow)
		return mHeight;
#if defined(__gnu_linux__)
	mHeight = FcWindowGL_X11_getClientHeight(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mHeight = FcWindowGL_WINAPI_getClientHeight(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
    mHeight = FcWindowGL_Android_getClientHeight(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mHeight;
}

FCDEF FcError_t FcWindowGL_fullscreen(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_fullscreen(&pWindow->mX11);
#elif defined(WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_fullscreen(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
#else
#error This OS is not supported!
#endif
gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_show(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_show(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_show(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
#else
#error The OS is not supported!
#endif
gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_dispatch(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_dispatch(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_dispatch(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
	mError = FcWindowGL_Android_dispatch(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
gError:
	return mError;
}
FCDEF FcError_t FcWindowGL_free(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_free(&pWindow->mX11);
	if (mError)
		goto gError;
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_free(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
	mError = FcWindowGL_Android_free(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif

gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_setTimer1(FcWindowGL_t* pWindow, size_t mTime, PFNFCWINDOWGLCALLBACKPROC pFunc, void* pData) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (!pWindow) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }
#if  defined(__gnu_linux__)
    mError = FcWindowGL_X11_setTimer1(&pWindow->mX11, mTime, pFunc, pData);
#elif defined(_WIN32) || defined(_WIN64)
    //mError = FcWindowGL_WINAPI_setTimer1(&pWindow->mWINAPI, mTime, pFunc, pData);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_killTimer1(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
#if  defined(__gnu_linux__)
	mError = FcWindowGL_X11_killTimer1(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	//mError = FcWindowGL_WINAPI_killTimer1(&pWindow->mWINAPI);
#elif defined(__ANDROID__)

#else
#error The OS is not supported!
#endif
gError:
	return mError;
}

FCDEF FcError_t FcWindowGL_GraphicsQueue_setErrorFunction(FcWindowGL_t* pWindow,
	PFNFCALGOPRODUCERCONSUMERERRORPROC pFunction,
	void* data) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_GraphicsQueue_setErrorFunction(&pWindow->mX11, pFunction, data);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_GraphicsQueue_setErrorFunction(&pWindow->mWINAPI, pFunction, data);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android_GraphicsQueue_setErrorFunction(&pWindow->mWindowAndroid, pFunction, data);
#else
#error The OS is not supported!
#endif
	return mError;
}

/*FCDEF FcError_t FcWindowGL_WindowQueue_push(FcWindowGL_t* pWindow,
	FcWindow_WindowQueue_e type,
	PFNFCWINDOWGLPUSHWINDOWQUEUEPROC pFunction,
	void* data0, void* data1) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;

#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_WindowQueue_push(&pWindow->mX11, type, pFunction, data0, data1);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_WindowQueue_push(&pWindow->mWINAPI, type, pFunction, data0, data1);
#elif defined(__ANDROID__)
	mError = FcWindowGL_Android_WindowQueue_push(&pWindow->mWindowAndroid, type, pFunction, data0, data1);
#else
#error The OS is not supported!
#endif
	return mError;
}*/

FCDEF FcError_t FcWindowGL_GraphicsQueue_push(FcWindowGL_t* pWindow,
	PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC pFunction,
	void* data) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;

#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_GraphicsQueue_push(&pWindow->mX11, pFunction, data);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_GraphicsQueue_push(&pWindow->mWINAPI, pFunction, data);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android_GraphicsQueue_push(&pWindow->mWindowAndroid, pFunction, data);
#else
#error The OS is not supported!
#endif
	return mError;
}

FCDEF FcError_t FcWindowGL_GraphicsQueue_pushCallback(FcWindowGL_t* pWindow,
                                                             PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC pFunction, void* data) {

    FcError_t mError = FCWINDOW_ERROR_NOERROR;
#if defined(__gnu_linux__)
    mError = FcWindowGL_X11_GraphicsQueue_pushCallback(&pWindow->mX11, pFunction, data);
#elif defined(_WIN32) || defined(_WIN64)
    mError = FcWindowGL_WINAPI_GraphicsQueue_pushCallback(&pWindow->mWINAPI, pFunction, data);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android_GraphicsQueue_pushCallback(&pWindow->mWindowAndroid, pFunction, data);
#else
#error The OS is not supported!
#endif
    return mError;
}

//FCDEF void FcWindowGL_setDraw(
//        FcWindowGL_t* pWindow,
//        PFNFCWINDOWGLDRAWCALLBACKPROC pCallback,
//        void* data_0, void* data_1, void* data_2) {
//#if defined(__gnu_linux__)
//    FcWindowGL_X11_setDraw(&pWindow->mX11, pCallback, data_0, data_1, data_2);
//#elif defined(_WIN32) || defined(_WIN64)
//    FcWindowGL_WINAPI_setDraw(&pWindow->mWINAPI, pCallback, data_0, data_1, data_2);
//#elif defined(__ANDROID__)
//    FcWindowGL_Android_setDraw(&pWindow->mWindowAndroid, pCallback, data_0, data_1, data_2);
//#else
//#error The OS is not supported!
//#endif
//}


FCDEF FcError_t FcWindowGL_GraphicsQueue_sync(FcWindowGL_t* pWindow){
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_GraphicsQueue_sync(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_GraphicsQueue_sync(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android_GraphicsQueue_sync(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mError;
}


FCDEF FcError_t FcWindowGL_GraphicsQueue_Callback_free(FcWindowGL_t* pWindow) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;

#if defined(__gnu_linux__)
	mError = FcWindowGL_X11_GraphicsQueue_Callback_free(&pWindow->mX11);
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcWindowGL_WINAPI_GraphicsQueue_Callback_free(&pWindow->mWINAPI);
#elif defined(__ANDROID__)
    mError = FcWindowGL_Android_GraphicsQueue_Callback_free(&pWindow->mWindowAndroid);
#else
#error The OS is not supported!
#endif
	return mError;
}


//FCDEF void FcWindowGL_setCallbackResizeWindow(
//	FcWindowGL_t* pWindow,
//	void (*callbackResizeWindow)(unsigned int width, unsigned int height, void* data_0, void* data_1),
//	void* data_0,
//	void* data_1) {
//#if defined(__gnu_linux__)
//	FcWindowGL_X11_setCallbackResizeWindow(&pWindow->mX11, callbackResizeWindow, data_0, data_1);
//#elif defined(_WIN32) || defined(_WIN64)
//	FcWindowGL_WINAPI_setCallbackResizeWindow(&pWindow->mWINAPI, callbackResizeWindow, data_0, data_1);
//#elif defined(__ANDROID__)
//    FcWindowGL_Android_setCallbackResizeWindow(&pWindow->mWindowAndroid, callbackResizeWindow, data_0, data_1);
//#else
//
//#error The OS is not supported!
//#endif
//}

//FCDEF void FcWindowGL_setCallbackKeyboard(
//	FcWindowGL_t* pWindow,
//	void (*callbackKeyboard)(unsigned int keyCode, unsigned int keyEvent, void* data_1, void* data_2),
//	void* data_0, void* data_1) {
//#if defined(__gnu_linux__)
//	FcWindowGL_X11_setCallbackKeyboard(&pWindow->mX11, callbackKeyboard, data_0, data_1);
//#elif defined(_WIN32) || defined(_WIN64)
//	FcWindowGL_WINAPI_setCallbackKeyboard(&pWindow->mWINAPI, callbackKeyboard, data_0, data_1);
//#elif defined(__ANDROID__)
//    FcWindowGL_Android_setCallbackKeyboard(&pWindow->mWindowAndroid, callbackKeyboard, data_0, data_1);
//#else
//#error The OS is not supported!
//#endif
//}
//
//FCDEF void FcWindowGL_setCallbackMouse(
//	FcWindowGL_t* pWindow,
//	size_t(*callbackMouse)(unsigned int x, unsigned int y, unsigned int touchKeyCode, void* data_0),
//	void* data_0) {
//#if defined(__gnu_linux__)
//	FcWindowGL_X11_setCallbackMouse(&pWindow->mX11, callbackMouse, data_0);
//#elif defined(_WIN32) || defined(_WIN64)
//	FcWindowGL_WINAPI_setCallbackMouse(&pWindow->mWINAPI, callbackMouse, data_0);
//#elif defined(__ANDROID__)
//    FcWindowGL_Android_setCallbackMouse(&pWindow->mWindowAndroid, callbackMouse, data_0);
//#else
//#error The OS is not supported!
//#endif
//}


//#include <time.h>
//
//#ifdef _WIN32
//#include <windows.h>
//#else
//#include <sys/time.h>
//#endif


FCDEF double FcWindowGL_getDeltaTime(FcWindowGL_t* pWindow) {
#ifdef _WIN32
	LARGE_INTEGER mCurrentTime, mFrequency;

	QueryPerformanceFrequency(&mFrequency);
	QueryPerformanceCounter(&mCurrentTime);

	if (pWindow->mLastTime.QuadPart == 0) {
		pWindow->mLastTime = mCurrentTime;
		return 0.0;
	}

	double delta = (double)(mCurrentTime.QuadPart - pWindow->mLastTime.QuadPart) / (double)mFrequency.QuadPart;

	pWindow->mLastTime = mCurrentTime;
	pWindow->mLastTimeSec = (double)mCurrentTime.QuadPart / (double)mFrequency.QuadPart;
	return delta;
#elif defined(__APPLE__) || defined(__linux__)
	struct timespec current_time;

	// clock_gettime поддерживается в Linux и в macOS (начиная с macOS 10.12 Sierra)
	clock_gettime(CLOCK_MONOTONIC, &current_time);

	if (pWindow->mLastTime.tv_sec == 0 && pWindow->mLastTime.tv_nsec == 0) {
		pWindow->mLastTime = current_time;
		return 0.0;
	}

	double delta = (double)(current_time.tv_sec - pWindow->mLastTime.tv_sec) +
	               (double)(current_time.tv_nsec - pWindow->mLastTime.tv_nsec) / 1000000000.0;

	pWindow->mLastTime = current_time;

	pWindow->mLastTimeSec = (double)current_time.tv_sec + ((double)current_time.tv_nsec / 1000000000.0);
	return delta;
#endif
}

#endif //FCWINDOW_FCWINDOWGL_DEFINITION_H
