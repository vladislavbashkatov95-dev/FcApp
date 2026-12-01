#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCPLATFORM_WGL_H__
#define __FCPLATFORM_WGL_H__

#include "FcPlatform_WGL_API.h"
#include "FcPlatform_GL_Functions.h"

typedef struct FcPlatform_WGL_t {
	UCHAR mWGL_ARB_create_context : 1;
	UCHAR mWGL_ARB_create_context_profile : 1;
	UCHAR mWGL_ARB_pbuffer : 1;
	UCHAR mWGL_ARB_pixel_format : 1;
	UCHAR mWGL_EXT_swap_control : 1;
	UCHAR mWGL_EXT_swap_control_tear : 1;

#ifndef WGL_EXT_PROTOTYPES
	FcLib_t mLib[2];
	//Gdi32.dll
	PFNCHOOSEPIXELFORMATPROC                mChoosePixelFormat;
	PFNDESCRIBEPIXELFORMATPROC              mDescribePixelFormat;
	PFNGETENHMETAFILEPIXELFORMATPROC        mGetEnhMetaFilePixelFormat;
	PFNGETPIXELFORMATPROC                   mGetPixelFormat;
	PFNSETPIXELFORMATPROC                   mSetPixelFormat;
	PFNSWAPBUFFERSPROC                      mSwapBuffers;
	//Opengl32.dll
	PFNWGLCOPYCONTEXTPROC                   m_wglCopyContext;
	PFNWGLCREATECONTEXTPROC                 m_wglCreateContext;
	PFNWGLCREATELAYERCONTEXTPROC            m_wglCreateLayerContext;
	PFNWGLDELETECONTEXTPROC                 m_wglDeleteContext;
	PFNWGLDESCRIBELAYERPLANEPROC            m_wglDescribeLayerPlane;
	PFNWGLGETCURRENTCONTEXTPROC             m_wglGetCurrentContext;
	PFNWGLGETCURRENTDCPROC                  m_wglGetCurrentDC;
	PFNWGLGETLAYERPALETTEENTRIESPROC        m_wglGetLayerPaletteEntries;
	PFNWGLGETPROCADDRESSPROC                m_wglGetProcAddress;
	PFNWGLMAKECURRENTPROC                   m_wglMakeCurrent;
	PFNWGLREALIZELAYERPALETTEPROC           m_wglRealizeLayerPalette;
	PFNWGLSETLAYERPALETTEENTRIESPROC        m_wglSetLayerPaletteEntries;
	PFNWGLSHARELISTSPROC                    m_wglShareLists;
	PFNWGLSWAPLAYERBUFFERSPROC              m_wglSwapLayerBuffers;
	PFNWGLUSEFONTBITMAPSAPROC               m_wglUseFontBitmapsA;
	PFNWGLUSEFONTBITMAPSWPROC               m_wglUseFontBitmapsW;
	PFNWGLUSEFONTOUTLINESAPROC              m_wglUseFontOutlinesA;
	PFNWGLUSEFONTOUTLINESWPROC              m_wglUseFontOutlinesW;
#endif //WGL_EXT_PROTOTYPES
	//WGL_ARB_extensions_string
	PFNWGLGETEXTENSIONSSTRINGARBPROC        m_wglGetExtensionsStringARB;
	//WGL_ARB_create_context_profile
	PFNWGLCREATECONTEXTATTRIBSARBPROC       m_wglCreateContextAttribsARB;
	//WGL_ARB_pbuffer
	PFNWGLCREATEPBUFFERARBPROC              m_wglCreatePbufferARB;
	PFNWGLGETPBUFFERDCARBPROC               m_wglGetPbufferDCARB;
	PFNWGLRELEASEPBUFFERDCARBPROC           m_wglReleasePbufferDCARB;
	PFNWGLDESTROYPBUFFERARBPROC             m_wglDestroyPbufferARB;
	PFNWGLQUERYPBUFFERARBPROC               m_wglQueryPbufferARB;
	//WGL_ARB_pixel_format
	PFNWGLGETPIXELFORMATATTRIBIVARBPROC     m_wglGetPixelFormatAttribivARB;
	PFNWGLGETPIXELFORMATATTRIBFVARBPROC     m_wglGetPixelFormatAttribfvARB;
	PFNWGLCHOOSEPIXELFORMATARBPROC          m_wglChoosePixelFormatARB;
	//WGL_EXT_swap_control
	PFNWGLSWAPINTERVALEXTPROC               m_wglSwapIntervalEXT;
	PFNWGLGETSWAPINTERVALEXTPROC            m_wglGetSwapIntervalEXT;
}FcPlatform_WGL_t;

FCDEF FcError_t FcPlatform_WGL(const FcPlatform_WINAPI_t* pPlatform_WINAPI, FcPlatform_WGL_t* pPlatform, FcPlatform_GL_Functions_t* pPlatformGL);
FCDEF FcError_t FcPlatform_WGL_free(FcPlatform_WGL_t* pPlatform);

FCDEF FcError_t FcPlatform_WGL(const FcPlatform_WINAPI_t* pPlatform_WINAPI, FcPlatform_WGL_t* pPlatform, FcPlatform_GL_Functions_t* pPlatformGL) {
	const char* mDeviceExtensions;
	FcError_t mError;
	int mNullPtr, mFormatIndex;
	HWND mWindow;
	HDC mHDC;
	HGLRC mContext;
	PIXELFORMATDESCRIPTOR mPfd;
	MSG msg;

	mPfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	mPfd.nVersion = 1;
	mPfd.dwFlags =
		PFD_DRAW_TO_WINDOW |
		PFD_SUPPORT_OPENGL |
		PFD_GENERIC_ACCELERATED |
		PFD_DOUBLEBUFFER;
	mPfd.iPixelType		= PFD_TYPE_RGBA;
	mPfd.cColorBits		= 24;
	mPfd.cRedBits		= 0;
	mPfd.cRedShift		= 0;
	mPfd.cGreenBits		= 0;
	mPfd.cGreenShift	= 0;
	mPfd.cBlueBits		= 0;
	mPfd.cBlueShift		= 0;
	mPfd.cAlphaBits		= 0;
	mPfd.cAlphaShift	= 0;
	mPfd.cAccumBits		= 0;
	mPfd.cAccumRedBits	= 0;
	mPfd.cAccumGreenBits = 0;
	mPfd.cAccumBlueBits = 0;
	mPfd.cAccumAlphaBits = 0;
	mPfd.cDepthBits = 0;
	mPfd.cStencilBits = 0;
	mPfd.cAuxBuffers = 0;
	mPfd.iLayerType = PFD_MAIN_PLANE;
	mPfd.bReserved = 0;
	mPfd.dwLayerMask = 0;
	mPfd.dwVisibleMask = 0;
	mPfd.dwDamageMask = 0;

	mNullPtr = mFormatIndex = 0;
	mWindow = 0;
	mHDC = 0;
	mContext = 0;
	if (!pPlatform_WINAPI ||
		!pPlatform) {
		if (!pPlatform)
			mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_WGL_pPlatform_NULL;
		else
			mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_WGL_pPlatform_WINAPI_NULL;

		goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
	if (pPlatform->mLib[0]) FcLib_free(pPlatform->mLib[0]);
	if (pPlatform->mLib[1]) FcLib_free(pPlatform->mLib[1]);

#ifndef WGL_EXT_PROTOTYPES
	pPlatform->mLib[0] = FcLib(TEXT("Gdi32.dll"));
	pPlatform->mLib[1] = FcLib(TEXT("Opengl32.dll"));
	if (!pPlatform->mLib[0] ||
		!pPlatform->mLib[1]) {
		mError = FCWINDOW_ERROR_FCLIB;
		FcWindow_Error("FcWindow: Failed to load WGL!", NULL);
		goto gError;
	}
#define LOAD_ENTRY_POINT(mLib, cast, ptr, name) \
mNullPtr = (((pPlatform->m##ptr = (cast)FcLib_function(mLib, name).f_v_v) == NULL) || mNullPtr)
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNCHOOSEPIXELFORMATPROC, ChoosePixelFormat, FC_WGL_ChoosePixelFormat);
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNDESCRIBEPIXELFORMATPROC, DescribePixelFormat, FC_WGL_DescribePixelFormat);
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNGETENHMETAFILEPIXELFORMATPROC, GetEnhMetaFilePixelFormat, FC_WGL_GetEnhMetaFilePixelFormat);
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNGETPIXELFORMATPROC, GetPixelFormat, FC_WGL_GetPixelFormat);
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNSETPIXELFORMATPROC, SetPixelFormat, FC_WGL_SetPixelFormat);
	LOAD_ENTRY_POINT(pPlatform->mLib[0], PFNSWAPBUFFERSPROC, SwapBuffers, FC_WGL_SwapBuffers);

	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLCOPYCONTEXTPROC, _wglCopyContext, FC_WGL_wglCopyContext);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLCREATECONTEXTPROC, _wglCreateContext, FC_WGL_wglCreateContext);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLCREATELAYERCONTEXTPROC, _wglCreateLayerContext, FC_WGL_wglCreateLayerContext);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLDELETECONTEXTPROC, _wglDeleteContext, FC_WGL_wglDeleteContext);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLDESCRIBELAYERPLANEPROC, _wglDescribeLayerPlane, FC_WGL_wglDescribeLayerPlane);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLGETCURRENTCONTEXTPROC, _wglGetCurrentContext, FC_WGL_wglGetCurrentContext);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLGETCURRENTDCPROC, _wglGetCurrentDC, FC_WGL_wglGetCurrentDC);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLGETLAYERPALETTEENTRIESPROC, _wglGetLayerPaletteEntries, FC_WGL_wglGetLayerPaletteEntries);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLGETPROCADDRESSPROC, _wglGetProcAddress, FC_WGL_wglGetProcAddress);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLMAKECURRENTPROC, _wglMakeCurrent, FC_WGL_wglMakeCurrent);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLREALIZELAYERPALETTEPROC, _wglRealizeLayerPalette, FC_WGL_wglRealizeLayerPalette);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLSETLAYERPALETTEENTRIESPROC, _wglSetLayerPaletteEntries, FC_WGL_wglSetLayerPaletteEntries);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLSHARELISTSPROC, _wglShareLists, FC_WGL_wglShareLists);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLSWAPLAYERBUFFERSPROC, _wglSwapLayerBuffers, FC_WGL_wglSwapLayerBuffers);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLUSEFONTBITMAPSAPROC, _wglUseFontBitmapsA, FC_WGL_wglUseFontBitmapsA);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLUSEFONTBITMAPSWPROC, _wglUseFontBitmapsW, FC_WGL_wglUseFontBitmapsW);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLUSEFONTOUTLINESAPROC, _wglUseFontOutlinesA, FC_WGL_wglUseFontOutlinesA);
	LOAD_ENTRY_POINT(pPlatform->mLib[1], PFNWGLUSEFONTOUTLINESWPROC, _wglUseFontOutlinesW, FC_WGL_wglUseFontOutlinesW);
#undef LOAD_ENTRY_POINT

	if (mNullPtr) {
		FcWindow_Error("FcWindow: Failed to load WGL functions!", NULL);
		mError = FCWINDOW_ERROR_FCLIB;
		goto gError;
	}

	mWindow = CreateWindow(FCWINDOWGL_REGISTER_CLASS, TEXT(""), WS_DISABLED, 0, 0, CW_USEDEFAULT, CW_USEDEFAULT, HWND_DESKTOP, NULL, pPlatform_WINAPI->mInstance, NULL);
	if (!mWindow) {
		FcWindow_Error("FcWindow: Failed to create window!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}
	mHDC = GetDC(mWindow);
	if (mHDC == NULL) {
		FcWindow_Error("FcWindow: Failed to get DC!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}

#ifndef WGL_EXT_PROTOTYPES
	mFormatIndex = pPlatform->mChoosePixelFormat(mHDC, &mPfd);
#else
	mFormatIndex = ChoosePixelFormat(mHDC, &mPfd);
#endif //WGL_EXT_PROTOTYPES
	if (mFormatIndex == 0) {
		FcWindow_Error("FcWindow: Failed to choose pixel format!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}
#ifndef WGL_EXT_PROTOTYPES
	if (pPlatform->mSetPixelFormat(mHDC, mFormatIndex, &mPfd) == FALSE)
#else
	if (SetPixelFormat(mHDC, mFormatIndex, &mPfd) == FALSE)
#endif //WGL_EXT_PROTOTYPES
	{
		FcWindow_Error("FcWindow: Failed to set pixel format!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}

#ifndef WGL_EXT_PROTOTYPES
	mContext = pPlatform->m_wglCreateContext(mHDC);
#else
	mContext = wglCreateContext(mHDC);
#endif //WGL_EXT_PROTOTYPES
	if (!mContext) {
		FcWindow_Error("FcWindow: Failed to create context!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}

#ifndef WGL_EXT_PROTOTYPES
	if (pPlatform->m_wglMakeCurrent(mHDC, mContext) == FALSE)
#else
	if (wglMakeCurrent(mHDC, mContext) == False)
#endif //WGL_EXT_PROTOTYPES
	{
		FcWindow_Error("FcWindow: Failed to make context current!", NULL);
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}

#define LOAD_ENTRY_EXT_POINT(cast, ptr, name) \
    mNullPtr = (((pPlatform->m##ptr = (cast)pPlatform->m_wglGetProcAddress((LPCSTR) name)) == NULL) || mNullPtr);
#else
	mNullPtr = (((pPlatform->m##ptr = (cast)wglGetProcAddress((LPCSTR)name)) == NULL) || mNullPtr);
#endif //WGL_EXT_PROTOTYPES

	LOAD_ENTRY_EXT_POINT(PFNWGLGETEXTENSIONSSTRINGARBPROC, _wglGetExtensionsStringARB, FC_WGL_wglGetExtensionsStringARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLCREATECONTEXTATTRIBSARBPROC, _wglCreateContextAttribsARB, FC_WGL_wglCreateContextAttribsARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLCREATEPBUFFERARBPROC, _wglCreatePbufferARB, FC_WGL_wglCreatePbufferARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLGETPBUFFERDCARBPROC, _wglGetPbufferDCARB, FC_WGL_wglGetPbufferDCARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLRELEASEPBUFFERDCARBPROC, _wglReleasePbufferDCARB, FC_WGL_wglReleasePbufferDCARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLDESTROYPBUFFERARBPROC, _wglDestroyPbufferARB, FC_WGL_wglDestroyPbufferARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLQUERYPBUFFERARBPROC, _wglQueryPbufferARB, FC_WGL_wglQueryPbufferARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLGETPIXELFORMATATTRIBIVARBPROC, _wglGetPixelFormatAttribivARB, FC_WGL_wglGetPixelFormatAttribivARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLGETPIXELFORMATATTRIBFVARBPROC, _wglGetPixelFormatAttribfvARB, FC_WGL_wglGetPixelFormatAttribfvARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLCHOOSEPIXELFORMATARBPROC, _wglChoosePixelFormatARB, FC_WGL_wglChoosePixelFormatARB);
	LOAD_ENTRY_EXT_POINT(PFNWGLSWAPINTERVALEXTPROC, _wglSwapIntervalEXT, FC_WGL_wglSwapIntervalEXT);
	LOAD_ENTRY_EXT_POINT(PFNWGLGETSWAPINTERVALEXTPROC, _wglGetSwapIntervalEXT, FC_WGL_wglGetSwapIntervalEXT);
#undef LOAD_ENTRY_EXT_POINT

	if (mNullPtr) {
		FcWindow_Error("FcWindow: Failed to load WGL extension functions!", NULL);
		mError = FCWINDOW_ERROR_FCLIB;
		goto gError;
	}
	FcPlatform_GL_Functions(pPlatformGL, &pPlatform->mLib[1], pPlatform->m_wglGetProcAddress);
	//if (mError)
	//	goto gError;

#ifndef WGL_EXT_PROTOTYPES
	mDeviceExtensions = pPlatform->m_wglGetExtensionsStringARB(mHDC);
#else
	mDeviceExtensions = wglGetExtensionsStringARB(mHDC);
#endif //WGL_EXT_PROTOTYPES
	if (!mDeviceExtensions) {
		FcWindow_Error("FcWindow: Failed to get WGL extensions!", NULL);
		goto gError;
	}
	if (!strstr(mDeviceExtensions, FC_WGL_ARB_extensions_string)) {
		FcWindow_Error("FcWindow: Failed to get WGL extensions!", NULL);
		goto gError;
	}
	if (strstr(mDeviceExtensions, FC_WGL_ARB_create_context))
		pPlatform->mWGL_ARB_create_context = TRUE;
	if (strstr(mDeviceExtensions, FC_WGL_ARB_create_context_profile))
		pPlatform->mWGL_ARB_create_context_profile = TRUE;
	if (strstr(mDeviceExtensions, FC_WGL_ARB_pbuffer))
		pPlatform->mWGL_ARB_pbuffer = TRUE;
	if (strstr(mDeviceExtensions, FC_WGL_ARB_pixel_format))
		pPlatform->mWGL_ARB_pixel_format = TRUE;
	if (strstr(mDeviceExtensions, FC_WGL_EXT_swap_control))
		pPlatform->mWGL_EXT_swap_control = TRUE;
	if (strstr(mDeviceExtensions, FC_WGL_EXT_swap_control_tear))
		pPlatform->mWGL_EXT_swap_control_tear = TRUE;

gError:
#ifndef WGL_EXT_PROTOTYPES
	if (pPlatform->m_wglMakeCurrent)
		pPlatform->m_wglMakeCurrent(NULL, NULL);
	if (pPlatform->m_wglDeleteContext && mContext)
		pPlatform->m_wglDeleteContext(mContext);
#else
		wglMakeCurrent(NULL, NULL);
	if (mContext)
		wglDeleteContext(mContext);
#endif //WGL_EXT_PROTOTYPES

	if (mWindow && mHDC)
		ReleaseDC(mWindow, mHDC);
	if (mWindow)
		if (IsWindow(mWindow)) {
			DestroyWindow(mWindow);
		}
	//while ((GetMessage(&msg, NULL, 0, 0)) > 0) {
	//	TranslateMessage(&msg);
	//	DispatchMessage(&msg);
	//}
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) > 0);

	//CloseWindow(mWindow);
	return mError;
}

FCDEF FcError_t FcPlatform_WGL_free(FcPlatform_WGL_t* pPlatform) {
	FcError_t mError;

	if (!pPlatform) {
		mError = FCWINDOW_ERROR_PLATFORM_FcPlatform_WGL_free_pPlatform_NULL;
		goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
#ifndef WGL_EXT_PROTOTYPES
	if (pPlatform->mLib[0]) FcLib_free(pPlatform->mLib[0]);
	if (pPlatform->mLib[1]) FcLib_free(pPlatform->mLib[1]);
#endif //WGL_EXT_PROTOTYPES
	memset(pPlatform, 0, sizeof(*pPlatform));

gError:
	return mError;
}

#endif //__FCPLATFORM_WGL_H__
#endif //_WIN32