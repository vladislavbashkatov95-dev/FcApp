#ifndef __FCGL_CONTEXT_DEFINITION_H__
#define __FCGL_CONTEXT_DEFINITION_H__

#include "FcWindow/FcConfig.h"
#include "FcWindow/FcError.h"
#include "../src/FcWGL_Definition.h"
#include "../src/FcGLX_Definition.h"
#include "../src/FcEGL_Definition.h"

FCDEF FcError_t FcGL_Context_Window_Native(FcPlatform_GL_t* pLib,
	FcGL_Context_Window_t* pContext,
	FcGL_Context_Window_Options_t* pOptions)
{
	FcError_t mError;
	if (!pLib ||
		!pContext ||
		!pOptions) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto  gError;
	}
#ifdef __FCGLX_DEFINITION_H__
	mError = FcGLX_Context(pLib, &pContext->mContext, &pOptions->mOptions);
	if (mError)
		goto gError;
#elif defined __FCWGL_DEFINITION_H__
	mError = FcWGL_Context(pLib, &pContext->mContext, &pOptions->mOptions);
	if (mError)
		goto gError;
#elif defined __FCEGL_DEFINITION_H__
        mError = FcEGL_Context(pLib, &pContext->mContext, &pOptions->mOptions);
        if (mError)
            goto gError;
#else
#error Not Support
#endif

gError:
	return mError;
}

FCDEF FcError_t FcGL_Context_Window_Native_free(FcPlatform_GL_t* pLib, FcGL_Context_Window_t* pContext) {
	FcError_t mError;
	if (!pContext ||
		!pLib) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}

#ifdef __FCGLX_DEFINITION_H__
	mError = FcGLX_Context_free(pLib, &pContext->mContext);
	if (mError)
		goto gError;
#elif defined __FCWGL_DEFINITION_H__
	mError = FcWGL_Context_free(pLib, &pContext->mContext);
#elif defined __FCEGL_DEFINITION_H__
    mError = FcEGL_Context_free(pLib, &pContext->mContext);
    if (mError)
        goto gError;
#else
#error Not Support
#endif
gError:
	return mError;
}

FCDEF FcError_t FcGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL,
	FcGL_Context_Window_t* pContext,
	FcGL_Context_Window_Options_t* pOptions) {
	FcError_t mError;
	if (!pPlatform_GL ||
		!pContext ||
		!pOptions) {
		if (!pOptions)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pOptions_NULL;
		if (!pContext)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pContext_NULL;
		if (!pPlatform_GL)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pPlatform_GL_NULL;
		goto gError;
	}
#ifdef __FCGLX_DEFINITION_H__
	mError = FcGLX_vSync_Enable(pPlatform_GL, &pContext->mContext, &pOptions->mOptions);
	if (mError)
		goto gError;
#elif defined __FCWGL_DEFINITION_H__
	mError = FcWGL_vSync_Enable(pPlatform_GL, &pContext->mContext);
	if (mError)
		goto gError;
#elif defined __FCEGL_DEFINITION_H__
    mError = FcEGL_vSync_Enable(pPlatform_GL, &pContext->mContext);
    if (mError)
        goto gError;
#else
#error Not Support
#endif
gError:
	return mError;
}

FCDEF FcError_t FcGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL,
	FcGL_Context_Window_t* pContext,
	FcGL_Context_Window_Options_t* pOptions) {
	FcError_t mError;
	if (!pPlatform_GL ||
		!pContext ||
		!pOptions) {
		if (!pOptions)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pOptions_NULL;
		if (!pContext)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pContext_NULL;
		if (!pPlatform_GL)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pPlatform_GL_NULL;
		goto gError;
	}
#ifdef __FCGLX_DEFINITION_H__
	mError = FcGLX_vSync_Disable(pPlatform_GL, &pContext->mContext, &pOptions->mOptions);
	if (mError)
		goto gError;
#elif defined __FCWGL_DEFINITION_H__
	mError = FcWGL_vSync_Disable(pPlatform_GL, &pContext->mContext);
	if (mError)
		goto gError;
#elif defined __FCEGL_DEFINITION_H__
    mError = FcEGL_vSync_Disable(pPlatform_GL, &pContext->mContext);
    if (mError)
        goto gError;
#else
#error Not Support
#endif
gError:
	return mError;
}

FCDEF FcError_t FcGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL,
	FcGL_Context_Window_t* pContext,
	FcGL_Context_Window_Options_t* pOptions) {
	FcError_t mError;
	if (!pPlatform_GL ||
		!pContext ||
		!pOptions) {
		if (!pOptions)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pOptions_NULL;
		if (!pContext)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pContext_NULL;
		if (!pPlatform_GL)
			mError = FCWINDOW_ERROR_GL_FcGL_vSync_Enable_pPlatform_GL_NULL;
		goto gError;
	}
#ifdef __FCGLX_DEFINITION_H__
	mError = FcGLX_vSync_Adaptive(pPlatform_GL, &pContext->mContext, &pOptions->mOptions);
	if (mError)
		goto gError;
#elif defined __FCWGL_DEFINITION_H__
	mError = FcWGL_vSync_Adaptive(pPlatform_GL, &pContext->mContext);
	if (mError)
		goto gError;
#elif defined __FCEGL_DEFINITION_H__
    mError = FcEGL_vSync_Adaptive(pPlatform_GL, &pContext->mContext);
    if (mError)
        goto gError;
#else
#error Not Support
#endif
gError:
	return mError;
}

#endif //__FCGL_CONTEXT_DEFINITION_H__
