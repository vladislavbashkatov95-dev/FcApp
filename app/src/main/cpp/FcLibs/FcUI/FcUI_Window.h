#ifndef _FCUI_WINDOW_H_
#define _FCUI_WINDOW_H_

#include "FcWindow/FcPlatform/FcPlatform.h"
#include "FcWindow.h"
#include "FcUI_Error.h"
#include "FcUI/FcUI_Input.h"

typedef struct _FcUI_Window_config_t {
	size_t mWidth;
	size_t mHeight;
	size_t mX;
	size_t mY;
	size_t mFullscreen;
	size_t mVSync;

	PFNFCUIINPUTFUNCTIONPROC mFunction;
	void* mData;
}FcUI_Window_config_t;

typedef struct FcUI_Window_t {
	FcPlatform_t*		mPlatform;
	FcWindow_t			mWindow;
}FcUI_Window_t;

FCUIDEF FcError_t FcUI_initUI(void* pUI, void* pConfig);
FCUIDEF FcError_t FcUI_free(void* pUI, void* pNULL);

FCUIDEF FcError_t FcUI_Window(FcUI_Window_t* pWindow, FcPlatform_t* pPlatform, FcUI_Window_config_t* pConfig, void* pUI);
FCUIDEF FcError_t FcUI_Window_free(FcUI_Window_t* pWindow);

FCUIDEF FcError_t FcUI_Window_callbackWindow(size_t uMSG, size_t wParam, size_t lParam, void* pData);
//FCUIDEF FcError_t FcUI_Window_WindowQueue_InitWindow_push(FcUI_Window_t* pWindow, PFNFCWINDOWPUSHWINDOWQUEUEPROC pFunction, void* pData0, void* pData1);

FCUIDEF FcError_t FcUI_Window_GraphicsQueue_push_GL(FcUI_Window_t* pWindow, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* pData);
FCUIDEF FcError_t FcUI_Window_GraphicsQueue_sync_GL(FcUI_Window_t* pWindow);
FCUIDEF FcError_t FcUI_Window_GraphicsQueue_Callback_push_GL(FcUI_Window_t* pWindow, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* pData);
FCUIDEF FcError_t FcUI_Window_GraphicsQueue_Callback_free_GL(FcUI_Window_t* pWindow);

FCUIDEF FcError_t FcUI_Window_dispatch(FcUI_Window_t* pWindow);
FCUIDEF FcWindow_t*  FcUI_Window_getWindow(FcUI_Window_t* pWindow) { return pWindow ? &pWindow->mWindow : NULL; };

FCUIDEF size_t FcUI_Window_getWidth(FcUI_Window_t* pWindow) { return pWindow ? FcWindow_getWidth(&pWindow->mWindow) : 0; };
FCUIDEF size_t FcUI_Window_getHeight(FcUI_Window_t* pWindow) { return pWindow ? FcWindow_getHeight(&pWindow->mWindow) : 0; };
FCUIDEF size_t FcUI_Window_getClientWidth(FcUI_Window_t* pWindow) { return pWindow ? FcWindow_getClientWidth(&pWindow->mWindow) : 0; }
FCUIDEF size_t FcUI_Window_getClientHeight(FcUI_Window_t* pWindow) { return pWindow ? FcWindow_getClientHeight(&pWindow->mWindow) : 0; }
FCUIDEF const FcPlatform_GL_t* FcUI_Window_getPlatform_GL(FcUI_Window_t* pWindow) { return pWindow ? FcWindow_getPlatform_GL(&pWindow->mWindow) : NULL; }

FCUIDEF FcError_t FcUI_Window(FcUI_Window_t* pWindow, FcPlatform_t* pPlatform, FcUI_Window_config_t* pConfig, void* pUI)
{
    size_t i;
	FcWindow_config_t 	mConfig;
	FcError_t 		mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pWindow && pPlatform && pConfig), FCUI_ERROR_PARAMETERS);
	mConfig.mHeight = pConfig->mHeight;
	mConfig.mWidth = pConfig->mWidth;
	mConfig.mX = pConfig->mX;
	mConfig.mY = pConfig->mY;
	mConfig.mCallbackWindow = FcUI_Window_callbackWindow;
	mConfig.mCallbackData = pUI;

	FCUISAFECALLF(mError, FcWindow(pPlatform, &pWindow->mWindow, &mConfig));
	if (pConfig->mFullscreen)
		FCUISAFECALLF(mError, FcWindow_fullscreen(&pWindow->mWindow));
	if (pConfig->mVSync)
		FCUISAFECALLF(mError, FcWindow_vSync_Enable(&pWindow->mWindow));

	pWindow->mPlatform = pPlatform;
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_free(FcUI_Window_t* pWindow) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	
	
	FCUISAFECALLF(mError, FcWindow_free(&pWindow->mWindow));

gError:
	return mError;
}


FCUIDEF FcError_t FcUI_Window_GraphicsQueue_push_GL(FcUI_Window_t* pWindow, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(&pWindow->mWindow, pFunction, pData));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_GraphicsQueue_sync_GL(FcUI_Window_t* pWindow){
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_sync_GL(&pWindow->mWindow));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_GraphicsQueue_Callback_push_GL(FcUI_Window_t* pWindow, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_Callback_push_GL(&pWindow->mWindow, pFunction, pData));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_GraphicsQueue_Callback_free_GL(FcUI_Window_t* pWindow) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_Callback_free_GL(&pWindow->mWindow));

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_dispatch(FcUI_Window_t* pWindow) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_dispatch(&pWindow->mWindow));
gError:
	return mError;
}



#endif //_FCUI_WINDOW_H_