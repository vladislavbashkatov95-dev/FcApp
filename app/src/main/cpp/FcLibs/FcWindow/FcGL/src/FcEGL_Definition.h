#ifdef __ANDROID__
#ifndef __FCEGL_DEFINITION_H__
#define __FCEGL_DEFINITION_H__


#include <EGL/egl.h>
#include "FcWindow/FcError.h"
//#include "src/FcGL/include/FcEGL.h"

FCDEF FcWindow_Error_t FcEGL_Context(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext, FcEGL_Context_Options_t* pSettings){
    FcWindow_Error_t mError = FCERROR_NOERROR;
    size_t i;
    EGLBoolean mResult = false;
    EGLint major = 0, minor = 0, red = 0, green = 0, blue = 0, depth = 0, format = 0, numConfigs = 0;;
    EGLDisplay mDisplay = NULL;
    EGLConfig* supportedConfigs = NULL;
    EGLConfig foundConfig = NULL;
    EGLSurface mSurface = NULL;
    const EGLint attribs[] = {
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT | EGL_OPENGL_ES2_BIT,
            EGL_SURFACE_TYPE,    EGL_WINDOW_BIT,
            EGL_BLUE_SIZE,       8,
            EGL_GREEN_SIZE,      8,
            EGL_RED_SIZE,        8,
            EGL_DEPTH_SIZE,      24,
            EGL_NONE
    };
    EGLContext mContext = EGL_NO_CONTEXT;
    EGLint contextAttribsES31[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 1, EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    EGLint contextAttribsES30[] = {EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    EGLint contextAttribsES20[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    const EGLint* contextAttribsList[] = {
            contextAttribsES31,
            contextAttribsES30,
            contextAttribsES20
    };
    const size_t numAttempts = sizeof(contextAttribsList) / sizeof(contextAttribsList[0]);

    FCLIBSSAFECALL(mError, pPlatform_GL, FCWINDOW_ERROR_PARAMETER_0);
    FCLIBSSAFECALL(mError, pContext, FCWINDOW_ERROR_PARAMETER_1);
    FCLIBSSAFECALL(mError, pSettings, FCWINDOW_ERROR_PARAMETER_2);
    mDisplay = pPlatform_GL->mPlatform_EGL.mDisplay;
    FCLIBSSAFECALL(mError, eglChooseConfig(mDisplay, attribs, NULL, 0, &numConfigs), FCWINDOW_ERROR_eglChooseConfig_count_failed);
    FCLIBSSAFECALL(mError, (supportedConfigs = (EGLConfig*)malloc(sizeof(EGLConfig) * (size_t)numConfigs)), FCWINDOW_ERROR_OOM);
    FCLIBSSAFECALL(mError, eglChooseConfig(mDisplay, attribs, supportedConfigs, numConfigs, &numConfigs), FCWINDOW_ERROR_eglChooseConfig_values_failed);

    for (i = 0; i < numConfigs; i++) {
        red = 0, green = 0, blue = 0, depth = 0;
        if (eglGetConfigAttrib(mDisplay, supportedConfigs[i], EGL_RED_SIZE, &red) &&
            eglGetConfigAttrib(mDisplay, supportedConfigs[i], EGL_GREEN_SIZE, &green) &&
            eglGetConfigAttrib(mDisplay, supportedConfigs[i], EGL_BLUE_SIZE, &blue) &&
            eglGetConfigAttrib(mDisplay, supportedConfigs[i], EGL_DEPTH_SIZE, &depth)) {
            if (red == 8 && green == 8 && blue == 8 && depth == 24) {
                foundConfig = supportedConfigs[i];
                break;
            }
        }
    }
    FCLIBSSAFECALL(mError, foundConfig, FCWINDOW_ERROR_No_suitable_config_found_using_first_available);
    for (i = 0; i < numAttempts; ++i) {
        mContext = eglCreateContext(mDisplay, foundConfig, NULL, contextAttribsList[i]);
        if (mContext != EGL_NO_CONTEXT) {
            break;
        }
    }
    FCLIBSSAFECALLOK(mError, mContext == EGL_NO_CONTEXT, FCWINDOW_ERROR_eglCreateContext_failed_for_all_versions);
    FCLIBSSAFECALL(mError, eglGetConfigAttrib(mDisplay, foundConfig, EGL_NATIVE_VISUAL_ID, &format), FCWINDOW_ERROR_eglGetConfigAttrib_format_failed);
    FCLIBSSAFECALLOK(mError, (EGL_NO_SURFACE == (mSurface = eglCreateWindowSurface(mDisplay, foundConfig, pSettings->mWindow, NULL))), FCWINDOW_ERROR_eglCreateContext_failed_for_all_versions);
    FCLIBSSAFECALL(mError, eglMakeCurrent(mDisplay, mSurface, mSurface, mContext), FCWINDOW_ERROR__eglMakeCurrent_failed);

    pContext->mDisplay = mDisplay;
    pContext->mSurface = mSurface;
    pContext->mContext = mContext;

    gError:
    if (supportedConfigs) free(supportedConfigs);
    if (mError != FCERROR_NOERROR) {
        if (mContext != EGL_NO_CONTEXT) {
            eglDestroyContext(mDisplay, mContext);
            mContext = EGL_NO_CONTEXT;
        }
        if (mSurface != EGL_NO_SURFACE) {
            eglDestroySurface(mDisplay, mSurface);
            mSurface = EGL_NO_SURFACE;
        }
        if (pContext) {
            pContext->mContext = EGL_NO_CONTEXT;
            pContext->mSurface = EGL_NO_SURFACE;
            pContext->mDisplay = EGL_NO_DISPLAY;
        }
    }
    return mError;
}

FCDEF FcWindow_Error_t FcEGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext){
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;


    return mError;
}

FCDEF FcWindow_Error_t FcEGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext){
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;


    return mError;
}

FCDEF FcWindow_Error_t FcEGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext){
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;


    return mError;
}

FCDEF FcWindow_Error_t FcEGL_Context_free(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext){
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
    if (pContext->mDisplay != EGL_NO_DISPLAY) {
        eglMakeCurrent(pContext->mDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (pContext->mContext  != EGL_NO_CONTEXT) {
            eglDestroyContext(pContext->mDisplay, pContext->mContext );
            pContext->mContext  = EGL_NO_CONTEXT;
        }
        if (pContext->mSurface != EGL_NO_SURFACE) {
            eglDestroySurface(pContext->mDisplay, pContext->mSurface);
            pContext->mSurface = EGL_NO_SURFACE;
        }
    }
    return mError;
}

#endif
#endif //__ANDROID__