#ifdef __ANDROID__
#ifndef __FCEGL_H__
#define __FCEGL_H__


//#include "../FcConfig.h"
#include "FcWindow/FcConfig.h"
#include "FcWindow/FcError.h"
#include "FcWindow/FcPlatform/FcPlatform.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
//#include "FcPlatform_EGL_API.h"

extern const char* s_eglExtension[];

typedef struct FcEGL_Context_Options_t {
	struct ANativeWindow* 	mWindow;
	unsigned        		mDebug : 1;
	unsigned        		sRGB : 1;
} FcEGL_Context_Options_t;

typedef struct FcEGL_Context_t {
	EGLSurface mSurface;
	EGLContext mContext;
    EGLDisplay mDisplay;
} FcEGL_Context_t;

FCDEF FcWindow_Error_t FcEGL_Context(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext, FcEGL_Context_Options_t* pSettings);
FCDEF FcWindow_Error_t FcEGL_Context_free(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext);
FCDEF FcWindow_Error_t FcEGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext);
FCDEF FcWindow_Error_t FcEGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext);
FCDEF FcWindow_Error_t FcEGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcEGL_Context_t* pContext);

#endif //__FCEGL_H__
#endif // __ANDROID__