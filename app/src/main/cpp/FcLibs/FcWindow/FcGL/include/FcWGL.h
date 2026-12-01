#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCWGL_H__
#define __FCWGL_H__

#include "FcWindow/FcConfig.h"
#include "FcWindow/FcPlatform/FcPlatform_WGL.h"

extern const char* s_wglExtension[];

typedef struct FcWGL_Context_Options_t {
	//unsigned        mScreen;
	unsigned        mMajor;
	unsigned        mMinor;
	HWND			mWindow;
	unsigned        mDebug : 1;
	unsigned        sRGB : 1;
} FcWGL_Context_Options_t;

typedef struct FcWGL_Context_t {
	HWND	mWindow;
	HGLRC	mContext;
	HDC     mHDC;
} FcWGL_Context_t;

typedef struct FcWGL_Context_PBuffer_t {
	HGLRC       mContext;
	HPBUFFERARB mBuffer0;
	HDC         mHDC;
} FcWGL_Context_PBuffer_t;

#define FC_WGL_ARB_extensions_string				s_wglExtension[0]
#define FC_WGL_ARB_create_context                   s_wglExtension[1]
#define FC_WGL_ARB_create_context_profile           s_wglExtension[2]
#define FC_WGL_ARB_pbuffer							s_wglExtension[3]
#define FC_WGL_ARB_pixel_format						s_wglExtension[4]
#define FC_WGL_EXT_swap_control						s_wglExtension[5]
#define FC_WGL_EXT_swap_control_tear				s_wglExtension[6]

FCDEF FcError_t FcWGL_Context(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext, FcWGL_Context_Options_t* pSettings);
FCDEF FcError_t FcWGL_Context_free(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);

#endif //__FCWGL_H_
#endif //WIN32