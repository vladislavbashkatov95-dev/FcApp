#ifdef __ANDROID__
#ifndef _FCWINDOWGL_ANDROID_H_
#define _FCWINDOWGL_ANDROID_H_

//#include "../FcGL/include/FcEGL.h"
#include "FcWindow/FcWindow/FcWindow_config.h"
#include "FcWindow/FcWindowGL/FcWindowGL/FcWindowGL_DrawQueue.h"

typedef struct _FcWindowGL_Android_t{
    FcError_t                   mError;
    FcPlatform_Android_t		*mPlatform_Android;
    FcPlatform_GL_t			    *mPlatform_GL;
    FcGL_Context_Window_t        mContext;
    FcWindowGL_DrawQueue_t	     mDrawQueue;
    //ASensorManager*             mSensorManager;
    //const ASensor*              mAccelerometerSensor;
    //ASensorEventQueue*          mSensorEventQueue;
    size_t mWidth;
    size_t mHeight;
    float mMouseX;
    float mMouseY;

    FcError_t(*FcWindow_callbackWindow)(size_t uMSG, size_t wParam, size_t lParam, void* pData);
    void* pData;
}FcWindowGL_Android_t;

typedef void (APIENTRYP PFNFCWINDOWGLCALLBACKPROC)(FcWindowGL_Android_t* pWindow, void* data_0, void* data_1, void* data_2);
typedef size_t (APIENTRYP PFNFCWINDOWGLDRAWCALLBACKPROC)(FcWindowGL_Android_t* pWindow, void* data_0, void* data_1, void *data_2);
typedef size_t (APIENTRYP PFNFCWINDOWGLPUSHGRAPHICSQUEUEPROC)(FcWindowGL_Android_t* pWindow, void* data);


FCDEF FcWindow_Error_t FcWindowGL_Android(FcPlatform_Android_t* pPlatform_Android, FcPlatform_GL_t* pPlatform_GL, FcWindowGL_Android_t* pWindow, FcWindow_config_t* pConfig);
FCDEF size_t FcWindowGL_Android_getWindowDPI(const FcWindowGL_Android_t* pWindow);

FCDEF size_t FcWindowGL_Android_getHeight(const FcWindowGL_Android_t* pWindow);
FCDEF size_t FcWindowGL_Android_getWidth(const FcWindowGL_Android_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_Android_dispatch(FcWindowGL_Android_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_free(FcWindowGL_Android_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_Android_fullscreen(FcWindowGL_Android_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_setTitle(FcWindowGL_Android_t* pWindow, const TCHAR* pText);
FCDEF FcWindow_Error_t FcWindowGL_Android_show(FcWindowGL_Android_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_Android_hideCursor(FcWindowGL_Android_t *pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_setCursorPosition(FcWindowGL_Android_t *pWindow, size_t x, size_t y);

FCDEF FcWindow_Error_t FcWindowGL_Android_vSync_Enable(FcWindowGL_Android_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_vSync_Disable(FcWindowGL_Android_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_vSync_Adaptive(FcWindowGL_Android_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_Callback_free(FcWindowGL_Android_t *pWindow);
FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_setErrorFunction(FcWindowGL_Android_t* pWindow, int (*pFunction)(size_t error, void* data), void* data);
FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_push(FcWindowGL_Android_t* pWindow, size_t(*pFunction)(FcWindowGL_Android_t* pWindow, void* data), void* data);
FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_pushCallback(FcWindowGL_Android_t* pWindow, size_t(*pFunction)(FcWindowGL_Android_t* pWindow, void* data), void* data);


#endif //_FCWINDOWGL_ANDROID_H_
#endif