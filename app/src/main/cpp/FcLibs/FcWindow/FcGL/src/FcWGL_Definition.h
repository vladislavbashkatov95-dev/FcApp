#if defined(_WIN32) || defined(_WIN64)
#ifndef __FCWGL_DEFINITION_H__
#define __FCWGL_DEFINITION_H__

FCDEF FcError_t FcWGL_Context(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext, FcWGL_Context_Options_t* pSettings);
FCDEF FcError_t FcWGL_Context_free(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);
FCDEF FcError_t FcWGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext);

FCDEF FcError_t FcWGL_Context(
    FcPlatform_GL_t* pPlatform_GL,
    FcWGL_Context_t* pContext,
    FcWGL_Context_Options_t* pSettings)
{
#define SET_ATTRIB(arr, atr, val, i) \
        arr[2 * i + 0] = atr; \
        arr[2 * i + 1] = val

    FcError_t mError, mError_createContext, mError_ContextProfile, mError_PixelFormat;
    INT mAttributeList[18], mContextList[10], i, formatIndex;
    UINT mNumberFormats;
    const char* mExtensions[4];
    const char* mDeviceExtensions;

    HWND dummyHWND;
    HDC dummyHDC;
    HGLRC dummyHGLRC;

    PIXELFORMATDESCRIPTOR pfd = {
        sizeof(PIXELFORMATDESCRIPTOR), 1,
        PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
        PFD_TYPE_RGBA,
        32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        24, 8, 0, PFD_MAIN_PLANE, 0, 0, 0, 0
    };

    if (!pPlatform_GL || !pContext || !pSettings) {
        if (!pSettings)    mError = FCWINDOW_ERROR_WGL_FcWGL_Context_pSettings;
        if (!pContext)     mError = FCWINDOW_ERROR_WGL_FcWGL_Context_pContext;
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_WGL_FcWGL_Context_pPlatform_GL;
        goto gError;
    }

    mError = mError_createContext = mError_ContextProfile = mError_PixelFormat = FCWINDOW_ERROR_NOERROR;
    mDeviceExtensions = NULL;

    SET_ATTRIB(mContextList, WGL_CONTEXT_MAJOR_VERSION_ARB, pSettings->mMajor, 0);
    SET_ATTRIB(mContextList, WGL_CONTEXT_MINOR_VERSION_ARB, pSettings->mMinor, 1);
    SET_ATTRIB(mContextList, WGL_CONTEXT_FLAGS_ARB, (pSettings->mDebug ? WGL_CONTEXT_DEBUG_BIT_ARB : 0), 2);
    SET_ATTRIB(mContextList, WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB, 3);
    SET_ATTRIB(mContextList, 0, 0, 4);

    SET_ATTRIB(mAttributeList, WGL_DRAW_TO_WINDOW_ARB, TRUE, 0);
    SET_ATTRIB(mAttributeList, WGL_SUPPORT_OPENGL_ARB, TRUE, 1);
    SET_ATTRIB(mAttributeList, WGL_DOUBLE_BUFFER_ARB, TRUE, 2);
    SET_ATTRIB(mAttributeList, WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB, 3);
    SET_ATTRIB(mAttributeList, WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB, 4);
    SET_ATTRIB(mAttributeList, WGL_COLOR_BITS_ARB, 24, 5);
    SET_ATTRIB(mAttributeList, WGL_DEPTH_BITS_ARB, 24, 6);
    SET_ATTRIB(mAttributeList, WGL_STENCIL_BITS_ARB, 8, 7);
    SET_ATTRIB(mAttributeList, 0, 0, 8);

    mExtensions[0] = "WGL_ARB_extensions_string";
    mExtensions[1] = "WGL_ARB_create_context";
    mExtensions[2] = "WGL_ARB_create_context_profile";
    mExtensions[3] = "WGL_ARB_pixel_format";

    dummyHWND = CreateWindowExA(
        0, "STATIC", "Dummy",
        WS_OVERLAPPEDWINDOW,
        0, 0, 1, 1,
        NULL, NULL, NULL, NULL
    );

    if (dummyHWND) {
        dummyHDC = GetDC(dummyHWND);
        formatIndex = ChoosePixelFormat(dummyHDC, &pfd);
        if (formatIndex) {
            SetPixelFormat(dummyHDC, formatIndex, &pfd);
            dummyHGLRC = wglCreateContext(dummyHDC);
            if (dummyHGLRC) {
                wglMakeCurrent(dummyHDC, dummyHGLRC);

                if (wglGetExtensionsStringARB) {
                    mDeviceExtensions = wglGetExtensionsStringARB(dummyHDC);
                }

                wglMakeCurrent(NULL, NULL);
                wglDeleteContext(dummyHGLRC);
            }
        }
        ReleaseDC(dummyHWND, dummyHDC);
        DestroyWindow(dummyHWND);
    }

    if (!mDeviceExtensions) {
        mError = FCWINDOW_ERROR_WGL_ARB_extensions;
        goto gError;
    }

    for (i = 0; i < 4; i++) {
        if (!strstr(mDeviceExtensions, mExtensions[i])) {
            if (i == 0) { mError = FCWINDOW_ERROR_WGL_ARB_extensions; goto gError; }
            if (i == 1) mError_createContext = FCWINDOW_ERROR_WGL_ARB_create_context;
            if (i == 2) mError_ContextProfile = FCWINDOW_ERROR_WGL_ARB_create_context_profile;
            if (i == 3) mError_PixelFormat = FCWINDOW_ERROR_WGL_ARB_pixel_format;
        }
    }

    pContext->mWindow = pSettings->mWindow;
    pContext->mHDC = GetDC(pSettings->mWindow);
    if (!pContext->mHDC) {
        mError = FCWINDOW_ERROR_WINAPI;
        goto gError;
    }

    if (mError_PixelFormat) {
        formatIndex = ChoosePixelFormat(pContext->mHDC, &pfd);
    }
    else {
        if (!wglChoosePixelFormatARB(pContext->mHDC, mAttributeList, NULL, 1, &formatIndex, &mNumberFormats)) {
            mError = FCWINDOW_ERROR_WINAPI;
            goto gError;
        }
    }

    if (!formatIndex || !DescribePixelFormat(pContext->mHDC, formatIndex, sizeof(pfd), &pfd) ||
        !SetPixelFormat(pContext->mHDC, formatIndex, &pfd)) {
        mError = FCWINDOW_ERROR_WINAPI;
        goto gError;
    }

    if (mError_ContextProfile) {
        SET_ATTRIB(mContextList, 0, 0, 3);
    }

    if (!mError_createContext && (pSettings->mMajor * 10 + pSettings->mMinor >= 31)) {
        pContext->mContext = wglCreateContextAttribsARB(pContext->mHDC, NULL, mContextList);

        if (!pContext->mContext) {
            for (i = 4; i >= 1 && !pContext->mContext; --i) {
                mContextList[1] = 3;
                mContextList[3] = i;
                pContext->mContext = wglCreateContextAttribsARB(pContext->mHDC, NULL, mContextList);
            }
        }
    }
    else {
        pContext->mContext = wglCreateContext(pContext->mHDC);
    }

    if (pContext->mContext == NULL) {
        mError = FCWINDOW_ERROR_WINAPI;
        goto gError;
    }

    if (!wglMakeCurrent(pContext->mHDC, pContext->mContext)) {
        mError = FCWINDOW_ERROR_WINAPI;
        goto gError;
    }

    return mError;

gError:
    FcWGL_Context_free(pPlatform_GL, pContext);
    return mError;
#undef SET_ATTRIB
}


FCDEF FcError_t FcWGL_Context_free(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext) {
	FcError_t mError;
	mError = FCWINDOW_ERROR_NOERROR;

	if (NULL == pPlatform_GL || NULL == pContext) {
		if (!pContext)     mError = FCWINDOW_ERROR_WGL_FcWGL_Context_free_pContext;
		if (!pPlatform_GL) mError = FCWINDOW_ERROR_WGL_FcWGL_Context_free_pPlatform_GL;
		goto gError;
	}

	if (wglGetCurrentContext() == pContext->mContext) {
		if (!wglMakeCurrent(NULL, NULL)) {
			mError = FCWINDOW_ERROR_WINAPI;
		}
	}

	if (pContext->mContext && pContext->mContext != INVALID_HANDLE_VALUE) {
		if (!wglDeleteContext(pContext->mContext)) {
			mError = FCWINDOW_ERROR_WINAPI;
		}
	}
	if (pContext->mWindow && pContext->mHDC) {
		if (!ReleaseDC(pContext->mWindow, pContext->mHDC)) {
			mError = FCWINDOW_ERROR_WINAPI;
		}
	}
	pContext->mContext = NULL;
	pContext->mHDC = NULL;
	pContext->mWindow = NULL;

gError:
	return mError;
}


FCDEF FcError_t FcWGL_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext) {
	const char* mDeviceExtensions;
	mDeviceExtensions = wglGetExtensionsStringARB(pContext->mHDC);
	if (strstr(mDeviceExtensions, FC_WGL_EXT_swap_control)) {
		wglSwapIntervalEXT(1);
	}
	else {
		return FCWINDOW_ERROR_WGL_EXT_swap_control;
	}
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcError_t FcWGL_vSync_Disable(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext) {
	const char* mDeviceExtensions;
	mDeviceExtensions = wglGetExtensionsStringARB(pContext->mHDC);
	if (strstr(mDeviceExtensions, FC_WGL_EXT_swap_control)) {
		wglSwapIntervalEXT(0);
	}
	else {
		return FCWINDOW_ERROR_WGL_EXT_swap_control;
	}
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcError_t FcWGL_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL, FcWGL_Context_t* pContext) {
	const char* mDeviceExtensions;
	mDeviceExtensions = wglGetExtensionsStringARB(pContext->mHDC);
	if (strstr(mDeviceExtensions, FC_WGL_EXT_swap_control_tear)) {
		wglSwapIntervalEXT(-1);
	}
	else {
		return FCWINDOW_ERROR_WGL_EXT_swap_control_tear;
	}
	return FCWINDOW_ERROR_NOERROR;
}

#endif //__FCWGL_DEFINITION_H__
#endif //_WIN32