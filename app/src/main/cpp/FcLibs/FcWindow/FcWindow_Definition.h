#ifndef WINDOWS_X11_FCWINDOW_DEFINITION_H
#define WINDOWS_X11_FCWINDOW_DEFINITION_H

typedef void(APIENTRYP PFNFCWINDOWDRAWCALLBACKPROC)(FcWindow_t* pWindow, void* data);
typedef union FcWindow_GraphicsQueue_t {
	PFNFCWINDOWPUSHGRAPHICSQUEUEPROC			mCallback;
	PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC          mGL;
	//PFNFCWINDOWGLPUSHWINDOWQUEUEPROC            mWindow;
}FcWindow_GraphicsQueue_t;

#include "FcWindowGL/FcWindowGL/FcWindowGL_Definition.h"

FCDEF void FcWindow_openConsole() {
	FcWindowGL_openConsole();
}

FCDEF double FcWindow_getTimeSec(FcWindow_t* pWindow){
	return FcWindowGL_getTimeSec(&pWindow->mWindow);
}

FCDEF FcError_t FcWindow(FcPlatform_t* pPlatform,
	FcWindow_t* pWindow,
	FcWindow_config_t* pConfig) {
	FcError_t mError;
	if (!pPlatform ||
		!pWindow ||
		!pConfig) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}

	mError = FcWindowGL(pPlatform, &pWindow->mWindow, pConfig);
	if (mError)
		goto gError;

gError:
	return mError;
}

FCDEF FcError_t FcWindow_vSync_Enable(FcWindow_t* pWindow) {
	return FcWindowGL_vSync_Enable(&pWindow->mWindow);
}

FCDEF FcError_t FcWindow_vSync_Disable(FcWindow_t* pWindow) {
	return FcWindowGL_vSync_Disable(&pWindow->mWindow);
}

FCDEF size_t FcWindow_getMouse_X(FcWindow_t* pWindow) {
	return FcWindowGL_getMouse_X(&pWindow->mWindow);
}

FCDEF FcError_t FcWindow_hideCursor(FcWindow_t* pWindow) {
	return FcWindowGL_hideCursor(&pWindow->mWindow);
}
FCDEF size_t FcWindow_getMouse_Y(FcWindow_t* pWindow) {
	return FcWindowGL_getMouse_Y(&pWindow->mWindow);
}
//FCDEF size_t FcWindow_getMouse_State(FcWindow_t* pWindow) {
//	return FcWindowGL_getMouse_State(&pWindow->mWindow);
//}
FCDEF FcError_t FcWindow_setCursorPos(FcWindow_t* pWindow, size_t x, size_t y) {
	return FcWindowGL_setCursorPosition(&pWindow->mWindow, x, y);
}

FCDEF const FcPlatform_GL_t* FcWindow_getPlatform_GL(FcWindow_t* pWindow) {
	const FcPlatform_GL_t* mPlatform;
	if (!pWindow)
		mPlatform = NULL;
	else
		mPlatform = FcWindowGL_getPlatform_GL(&pWindow->mWindow);
	return mPlatform;
}

FCDEF FcError_t FcWindow_fullscreen(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_fullscreen(&pWindow->mWindow);
gError:
	return mError;
}

FCDEF FcError_t FcWindow_setTitle(FcWindow_t* pWindow,
	const TCHAR* pText) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_setTitle(&pWindow->mWindow, pText);
gError:
	return mError;
}

FCDEF FcError_t FcWindow_setTitleC(FcWindow_t* pWindow,
	const char* pText) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_setTitleC(&pWindow->mWindow, pText);
gError:
	return mError;
}

FCDEF FcError_t FcWindow_show(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_show(&pWindow->mWindow);

gError:
	return mError;
}

FCDEF FcError_t FcWindow_dispatch(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_dispatch(&pWindow->mWindow);

gError:
	return mError;
}

FCDEF FcError_t FcWindow_setTimer1(FcWindow_t* pWindow, size_t mTime, PFNFCWINDOWGLCALLBACKPROC pFunc, void* pData) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_setTimer1(&pWindow->mWindow, mTime, pFunc, pData);
gError:
	return mError;
}

FCDEF FcError_t FcWindow_killTimer1(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_killTimer1(&pWindow->mWindow);
gError:
	return mError;
}

FCDEF size_t FcWindow_getWidth(FcWindow_t* pWindow) {
	if (!pWindow)
		return 0;
	return FcWindowGL_getWidth(&pWindow->mWindow);
}

FCDEF size_t FcWindow_getWindowDPI(FcWindow_t* pWindow) {
	if (!pWindow)
		return 0;
	return FcWindowGL_getWindowDPI(&pWindow->mWindow);
}

FCDEF size_t FcWindow_getHeight(FcWindow_t* pWindow) {
	if (!pWindow)
		return 0;
	return FcWindowGL_getHeight(&pWindow->mWindow);
}

FCDEF size_t FcWindow_getClientHeight(FcWindow_t* pWindow) {
	if (!pWindow)
		return 0;
	return FcWindowGL_getClientHeight(&pWindow->mWindow);
}

FCDEF size_t FcWindow_getClientWidth(FcWindow_t* pWindow) {
	if (!pWindow)
		return 0;
	return FcWindowGL_getClientWidth(&pWindow->mWindow);
}

FCDEF FcError_t FcWindow_free(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_free(&pWindow->mWindow);
	if (mError)
		goto gError;
gError:
	return mError;
}

FCDEF FcError_t FcWindow_GraphicsQueue_setErrorFunction_GL(FcWindow_t* pWindow,
	PFNFCALGOPRODUCERCONSUMERERRORPROC pFunction,
	void* data) {
	FcError_t mError;
	if (!pWindow ||
		!pFunction ||
		!data) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_GraphicsQueue_setErrorFunction(&pWindow->mWindow, pFunction, data);
	if (mError)
		goto gError;
gError:
	return mError;
}

FCDEF FcError_t FcWindow_GraphicsQueue_push_GL(FcWindow_t* pWindow,
	PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction,
	void* data) {
	FcWindow_GraphicsQueue_t mFunction;
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow ||
		!pFunction) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mFunction.mCallback = pFunction;
	mError = FcWindowGL_GraphicsQueue_push(&pWindow->mWindow, mFunction.mGL, data);
	if (mError)
		goto gError;

gError:
	return mError;
}

FCDEF FcError_t FcWindow_GraphicsQueue_sync_GL(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_GraphicsQueue_sync(&pWindow->mWindow);

gError:
	return mError;
}

FCDEF FcError_t FcWindow_GraphicsQueue_Callback_push_GL(FcWindow_t* pWindow,
	PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction,
	void* data) {
	FcWindow_GraphicsQueue_t mFunction;
	FcError_t mError;
	if (!pWindow ||
		!pFunction) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mFunction.mCallback = pFunction;
	mError = FcWindowGL_GraphicsQueue_pushCallback(&pWindow->mWindow, mFunction.mGL, data);
	if (mError)
		goto gError;
gError:
	return mError;
}

FCDEF FcError_t FcWindow_GraphicsQueue_Callback_free_GL(FcWindow_t* pWindow) {
	FcError_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FcWindowGL_GraphicsQueue_Callback_free(&pWindow->mWindow);
	if (mError)
		goto gError;
gError:
	return mError;
}
#endif //WINDOWS_X11_FCWINDOW_DEFINITION_H