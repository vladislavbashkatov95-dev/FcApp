//
// Created by human on 16.02.23.
//

#ifndef WINDOWS_X11_FCWINDOW_H
#define WINDOWS_X11_FCWINDOW_H

#include "FcWindow/FcConfig.h"
#include "FcWindow/FcError.h"
#include "FcWindow/FcPlatform/FcPlatform.h"

#include "FcWindow/FcWindow/FcWindow_config.h"
#include "FcWindow/FcWindow/FcWindow_mouse.h"
#include "FcWindow/FcWindow/FcWindow_keyboard.h"
#include "FcWindow/FcWindow/FcWindow_event.h"

#include "FcWindow/FcWindowGL/FcWindowGL/FcWindowGL.h"


typedef struct FcWindow_t {
	FcWindowGL_t mWindow;
}FcWindow_t;

typedef size_t (APIENTRYP PFNFCWINDOWPUSHGRAPHICSQUEUEPROC)(FcWindow_t* pWindow, void* data);
//typedef size_t (APIENTRYP PFNFCWINDOWPUSHWINDOWQUEUEPROC)(void* data0, void* data1);


FCDEF void FcWindow_openConsole();
FCDEF FcError_t FcWindow(FcPlatform_t* pPlatform, FcWindow_t* pWindow, FcWindow_config_t* pConfig);
FCDEF double FcWindow_getTimeSec(FcWindow_t* pWindow);
FCDEF FcError_t FcWindow_vSync_Enable(FcWindow_t* pWindow);
FCDEF FcError_t FcWindow_vSync_Disable(FcWindow_t* pWindow);
FCDEF FcError_t FcWindow_setTitle(FcWindow_t* pWindow, const TCHAR* pText);
FCDEF FcError_t FcWindow_setTitleC(FcWindow_t* pWindow, const char* pText);
FCDEF FcError_t FcWindow_dispatch(FcWindow_t* pWindow);

FCDEF FcError_t FcWindow_hideCursor(FcWindow_t *pWindow);
FCDEF FcError_t FcWindow_setCursorPos(FcWindow_t *pWindow, size_t x, size_t y);

FCDEF FcError_t FcWindow_free(FcWindow_t* pWindow);
FCDEF size_t FcWindow_getWidth(FcWindow_t* pWindow);
FCDEF size_t FcWindow_getHeight(FcWindow_t* pWindow);
FCDEF size_t FcWindow_getClientWidth(FcWindow_t* pWindow);
FCDEF size_t FcWindow_getClientHeight(FcWindow_t* pWindow);

FCDEF size_t FcWindow_getWindowDPI(FcWindow_t* pWindow);
FCDEF FcError_t FcWindow_fullscreen(FcWindow_t* pWindow);
FCDEF const FcPlatform_GL_t* FcWindow_getPlatform_GL(FcWindow_t* pWindow);

#ifndef __ANDROID__
FCDEF FcError_t FcWindow_GraphicsQueue_push_GL(FcWindow_t* pWindow,          PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* data);
FCDEF FcError_t FcWindow_GraphicsQueue_Callback_push_GL(FcWindow_t* pWindow, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunction, void* data);
FCDEF FcError_t FcWindow_GraphicsQueue_setErrorFunction_GL(FcWindow_t* pWindow, PFNFCALGOPRODUCERCONSUMERERRORPROC pFunction, void* data);
FCDEF FcError_t FcWindow_setTimer1(FcWindow_t* pWindow, size_t mTime, PFNFCWINDOWGLCALLBACKPROC pFunc, void* pData);
FCDEF FcError_t FcWindow_killTimer1(FcWindow_t* pWindow);
#endif

//FCDEF FcError_t FcWindow_WindowQueue_push(FcWindow_t* pWindow, FcWindow_WindowQueue_e type, PFNFCWINDOWPUSHWINDOWQUEUEPROC pFunction, void* data0, void* data1);

FCDEF FcError_t FcWindow_GraphicsQueue_Callback_free_GL(FcWindow_t* pWindow);

//#include "FcWindow/FcError/FcError_Definition.h"
#include "FcWindow/FcWindow_Definition.h"





#endif //WINDOWS_X11_FCWINDOW_H
