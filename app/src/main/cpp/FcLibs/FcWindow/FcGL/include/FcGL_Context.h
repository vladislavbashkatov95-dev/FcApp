#ifndef __FCGL_CONTEXT_H__
#define __FCGL_CONTEXT_H__

#include "FcWGL.h"
#include "FcGLX.h"
#include "FcEGL.h"

#include "FcGL_Context_API.h"
#include "FcWindow/FcConfig.h"
#include "FcWindow/FcError.h"

typedef struct {
#ifdef __FCWGL_H__
	FcWGL_Context_t mContext;
#elif defined __FCGLX_H__
	FcGLX_Context_t mContext;
#elif defined __FCEGL_H__
    FcEGL_Context_t mContext;
#endif
}FcGL_Context_Window_t;

typedef struct {
#ifdef __FCWGL_H__
	FcWGL_Context_PBuffer_t mPBuffer;
#elif defined __FCGLX_H__
	FcGLX_Context_PBuffer_t mPBuffer;
#endif
}FcGL_Context_PBuffer_t;

typedef struct {
	unsigned mWidth;
	unsigned mHeight;
}FcGL_Context_PBuffer_Settings_t;

typedef struct {
#ifdef __FCGLX_H__
	FcGLX_Context_Options_t mOptions;
#elif defined __FCWGL_H__
	FcWGL_Context_Options_t mOptions;
#elif defined __FCEGL_H__
    FcEGL_Context_Options_t mOptions;
#endif
}FcGL_Context_Window_Options_t;

FCDEF FcError_t FcGL_Context_Window_Native(FcPlatform_GL_t* pPlatform, FcGL_Context_Window_t* pContext, FcGL_Context_Window_Options_t* pOptions);
FCDEF FcError_t FcGL_Context_Window_Native_free(FcPlatform_GL_t* pPlatform, FcGL_Context_Window_t* pContext);

FCDEF FcError_t FcGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcGL_Context_Window_t* pContext, FcGL_Context_Window_Options_t* pOptions);
FCDEF FcError_t FcGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcGL_Context_Window_t* pContext, FcGL_Context_Window_Options_t* pOptions);
FCDEF FcError_t FcGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcGL_Context_Window_t* pContext, FcGL_Context_Window_Options_t* pOptions);

FCDEF FcError_t FcGL_Context_PBuffer_Native(FcPlatform_GL_t* pPlatform, FcGL_Context_PBuffer_t* pContext, FcGL_Context_PBuffer_Settings_t* pSettings);
FCDEF FcError_t FcGL_Context_PBuffer_Native_free(FcPlatform_GL_t* pPlatform, FcGL_Context_PBuffer_t* pContext);

#include "../src/FcGL_Context_Definition.h"

#endif //__FCGL_CONTEXT_H__
