#ifdef __ANDROID__
#ifndef __FCPLATFORM_EGL_H__
#define __FCPLATFORM_EGL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <EGL/egl.h>
#include "../FcConfig.h"
#include "../FcError.h"

typedef struct _FcPlatform_EGL_t{
    EGLDisplay mDisplay;
    EGLint mMajor;
    EGLint mMinor;
}FcPlatform_EGL_t;


FCDEF FcError_t FcPlatform_EGL(FcPlatform_EGL_t* pPlatform);
FCDEF FcError_t FcPlatform_EGL_free(FcPlatform_EGL_t* pPlatform);


FCDEF FcError_t FcPlatform_EGL(FcPlatform_EGL_t* pPlatform) {
    FcError_t mError = FCERROR_NOERROR;

    FCLIBSSAFECALL(mError, pPlatform, FCWINDOW_ERROR_PARAMETER_0);
    FCLIBSSAFECALLOK(mError, (EGL_NO_DISPLAY == (pPlatform->mDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY))), FCWINDOW_ERROR_EGL_NO_DISPLAY);
    FCLIBSSAFECALL(mError, eglInitialize(pPlatform->mDisplay, &pPlatform->mMajor, &pPlatform->mMinor), FCWINDOW_ERROR_eglInitialize_failed);




gError:
    if (mError != FCERROR_NOERROR) {
        if (pPlatform) {
            pPlatform->mDisplay = EGL_NO_DISPLAY;
        }
    }
    return mError;
}

FCDEF FcError_t FcPlatform_EGL_free(FcPlatform_EGL_t* pPlatform){
    FcError_t mError = FCERROR_NOERROR;
    if (pPlatform->mDisplay != EGL_NO_DISPLAY) {
        eglTerminate(pPlatform->mDisplay );
        pPlatform->mDisplay = EGL_NO_DISPLAY;
    }


gError:
    return mError;
}


#ifdef __cplusplus
}
#endif
#endif //__FCPLATFORM_EGL_H__
#endif