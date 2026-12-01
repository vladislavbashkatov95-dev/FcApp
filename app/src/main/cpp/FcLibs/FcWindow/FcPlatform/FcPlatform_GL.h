#ifndef FCWINDOW_FCPLATFORM_GL_H
#define FCWINDOW_FCPLATFORM_GL_H

//#include "FcLib.h"
#include "FcWindow/FcConfig.h"
#include "FcWindow/FcError.h"

#include "FcPlatform_GL_API.h"

#include "FcPlatform_GLX.h"
#include "FcPlatform_WGL.h"

typedef struct FcPlatform_GL_t {

#if defined(__gnu_linux__)
	FcPlatform_GLX_t mGLX;
    FcPlatform_GL_Functions_t mGL;
#elif defined(_WIN32) || defined(_WIN64)
	FcPlatform_WGL_t mWGL;
    FcPlatform_GL_Functions_t mGL;
#elif defined(__ANDROID__)
    FcPlatform_EGL_t  mPlatform_EGL;
#endif
} FcPlatform_GL_t;

#if defined(_WIN32) || defined(_WIN64)
#define FCPLATFORM_GL_SYSTEM const FcPlatform_WINAPI_t
#elif defined(__gnu_linux__)
#define FCPLATFORM_GL_SYSTEM const FcPlatform_X11_t
#elif defined(__ANDROID__)
#define FCPLATFORM_GL_SYSTEM const void
#else
#error This OS is not supported!
#endif

FCDEF FcError_t FcPlatform_GL(FCPLATFORM_GL_SYSTEM* pPlatform, FcPlatform_GL_t * pPlatform_GL);
FCDEF FcError_t FcPlatform_GL_free(FcPlatform_GL_t* pPlatformGL);


FCDEF FcError_t FcPlatform_GL(FCPLATFORM_GL_SYSTEM* pPlatform, FcPlatform_GL_t* pPlatform_GL)
{
	size_t mNullPtr;
	FcError_t mError;
	if (!pPlatform_GL) {
		mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_GL_pPlatform_GL_NULL;
		goto gError;
	}
	mNullPtr = 0;

#if defined(_WIN32) || defined(_WIN64)
	mError = FcPlatform_WGL(pPlatform, &pPlatform_GL->mWGL, &pPlatform_GL->mGL);
#elif defined(__gnu_linux__)
	mError = FcPlatform_GLX(pPlatform, &pPlatform_GL->mGLX, &pPlatform_GL->mGL);
#elif defined(__ANDROID__)
    FCLIBSSAFECALLF(mError, FcPlatform_EGL(&pPlatform_GL->mPlatform_EGL));
#else
#error This OS is not supported!
#endif
	if (mError)
		goto gError;

gError:
	return mError;

#undef LOAD_ENTRY_POINT
}

FCDEF FcError_t FcPlatform_GL_free(FcPlatform_GL_t* pPlatform_GL) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pPlatform_GL) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}

#if defined(_WIN32) || defined(_WIN64)
	mError = FcPlatform_WGL_free(&pPlatform_GL->mWGL);
    FcPlatform_GL_Functions_free(&pPlatform_GL->mGL);
#elif defined(__gnu_linux__)
	mError = FcPlatform_GLX_free(&pPlatform_GL->mGLX);
    FcPlatform_GL_Functions_free(&pPlatform_GL->mGL);
#elif defined(__ANDROID__)
    FCLIBSSAFECALLF(mError, FcPlatform_EGL_free(&pPlatform_GL->mPlatform_EGL));
#else
#error This OS is not supported!
#endif

gError:
	return mError;
}

#undef FCPLATFORM_GL_SYSTEM
#endif //FCWINDOW_FCPLATFORM_GL_H
