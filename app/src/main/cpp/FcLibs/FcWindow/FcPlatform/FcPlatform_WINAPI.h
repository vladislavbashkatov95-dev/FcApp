#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCPLATFORM_WINAPI_H__
#define __FCPLATFORM_WINAPI_H__

#include "FcWindow/FcError.h"
#include "FcWindow/FcConfig.h"

#include "FcPlatform_WINAPI_API.h"

typedef struct FcPlatform_WINAPI_t FcPlatform_WINAPI_t;

struct FcPlatform_WINAPI_t {
	HINSTANCE	mInstance;
	INT			mCmdShow;
	LPSTR		mLineCMD;
	UINT		mAtom_GL_ERROR;
};

FCDEF FcError_t FcPlatform_WINAPI(FcPlatform_WINAPI_t* pPlatform);
FCDEF FcError_t FcPlatform_WINAPI_free(FcPlatform_WINAPI_t* pPlatform);

#endif //__FCPLATFORM_WINAPI_H__
#endif //WIN32