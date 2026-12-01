#ifndef FCWINDOW_FCPLATFORM_H
#define FCWINDOW_FCPLATFORM_H

//#define GLX_GLXEXT_PROTOTYPES

//#include "FcLib.h"
#include "FcPlatform_X11.h"
#include "FcPlatform_WINAPI.h"
#include "FcPlatform_EGL.h"
#include "FcPlatform_Android.h"

#include "FcPlatform_GL.h"


typedef struct FcPlatform_t {
#if defined(__gnu_linux__)
	FcPlatform_X11_t mPlatform_X11;
#elif defined(_WIN32) || defined(_WIN64)
	FcPlatform_WINAPI_t mPlatform_WINAPI;
#elif __ANDROID__
	FcPlatform_Android_t    mPlatform_Android;
#endif

	FcPlatform_GL_t         mPlatform_GL;

} FcPlatform_t;

FCDEF FcError_t FcPlatform(FcPlatform_t* pPlatform);
FCDEF FcError_t FcPlatform_free(FcPlatform_t* pPlatform);



#include "FcPlatform_WINAPI_Definition.h"
#include "FcPlatform_X11_Definition.h"


FCDEF FcError_t FcPlatform(FcPlatform_t* pPlatform) {
	FcError_t mError;
#if defined(__gnu_linux__)
	FcPlatform_X11_settings_t mSettings = { true };
#endif
	if (!pPlatform) {
		mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_pPlatform_NULL;
		goto gError;
	}

#if defined(__gnu_linux__)
	mError = FcPlatform_X11(&pPlatform->mPlatform_X11, &mSettings);
	if (mError)
		goto gError;
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcPlatform_WINAPI(&pPlatform->mPlatform_WINAPI);
	if (mError)
		goto gError;
#elif defined(__ANDROID__)
	mError = FcPlatform_Android(&pPlatform->mPlatform_Android);
	if (mError)
		goto gError;
#endif

#if defined(_WIN32) || defined(_WIN64)
	mError = FcPlatform_GL(&pPlatform->mPlatform_WINAPI, &pPlatform->mPlatform_GL);
#elif defined(__gnu_linux__)
	mError = FcPlatform_GL(&pPlatform->mPlatform_X11, &pPlatform->mPlatform_GL);
#elif defined(__ANDROID__)
    mError = FcPlatform_GL(NULL, &pPlatform->mPlatform_GL);
#else
#error This OS is not supported!
#endif
	if (mError)
		goto gError;


	return mError;
gError:
	FcPlatform_free(pPlatform);
	return mError;
}

FCDEF FcError_t FcPlatform_free(FcPlatform_t* pPlatform) {
	FcError_t mError;
	if (!pPlatform) {
		mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_free_pPlatform_NULL;
		goto gError;
	}
#if defined(__gnu_linux__)
	mError = FcPlatform_X11_free(&pPlatform->mPlatform_X11);
	if (mError) {
		goto gError;
	}
#elif defined(_WIN32) || defined(_WIN64)
	mError = FcPlatform_WINAPI_free(&pPlatform->mPlatform_WINAPI);
	if (mError)
		goto gError;
#elif defined(__ANDROID__)
    mError = FcPlatform_Android_free(&pPlatform->mPlatform_Android);
    if (mError)
        goto gError;
#endif

	mError = FcPlatform_GL_free(&pPlatform->mPlatform_GL);
	if (mError)
		goto gError;

	memset(pPlatform, 0, sizeof(*pPlatform));
gError:
	return mError;
}

#endif //FCWINDOW_FCPLATFORM_H
