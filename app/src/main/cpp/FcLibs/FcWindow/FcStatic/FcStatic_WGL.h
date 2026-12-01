#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCSTATIC_WGL_H__
#define __FCSTATIC_WGL_H__

#include "FcWindow/FcConfig.h"
#include "FcLib.h"

const TCHAR* s_wglLibs[] = {
		TEXT("Gdi32.dll"),
		TEXT("Opengl32.dll")
};

const char* s_wglErrors[] = {
		"WGL_ERROR_INVALID_DATA",
		"WGL_ERROR_DC_NOT_FOUND",
		0
};

const char* s_wglExtension[] = {
		"WGL_ARB_extensions_string",
		"WGL_ARB_create_context",
		"WGL_ARB_create_context_profile",
		"WGL_ARB_pbuffer",
		"WGL_ARB_pixel_format",
		"WGL_EXT_swap_control",
		"WGL_EXT_swap_control_tear",
		0
};

const char* s_wglFunctions[] = {
		"ChoosePixelFormat",
		"DescribePixelFormat",
		"GetEnhMetaFilePixelFormat",
		"GetPixelFormat",
		"SetPixelFormat",
		"SwapBuffers",
		"wglCopyContext",
		"wglCreateContext",
		"wglCreateLayerContext",
		"wglDeleteContext",
		"wglDescribeLayerPlane",
		"wglGetCurrentContext",
		"wglGetCurrentDC",
		"wglGetLayerPaletteEntries",
		"wglGetProcAddress",
		"wglMakeCurrent",
		"wglRealizeLayerPalette",
		"wglSetLayerPaletteEntries",
		"wglShareLists",
		"wglSwapLayerBuffers",
		"wglUseFontBitmaps",
		"wglUseFontBitmapsA",
		"wglUseFontBitmapsW",
		"wglUseFontOutlines",
		"wglUseFontOutlinesA",
		"wglUseFontOutlinesW",

		"wglGetExtensionsStringARB",

		"wglCreateContextAttribsARB",

		"wglCreatePbufferARB",
		"wglGetPbufferDCARB",
		"wglReleasePbufferDCARB" ,
		"wglDestroyPbufferARB",
		"wglQueryPbufferARB",

		"wglGetPixelFormatAttribivARB",
		"wglGetPixelFormatAttribfvARB",
		"wglChoosePixelFormatARB",

		"wglSwapIntervalEXT",
		"wglGetSwapIntervalEXT"
};

#endif //__FCSTATIC_WGL_H__
#endif //_WIN32