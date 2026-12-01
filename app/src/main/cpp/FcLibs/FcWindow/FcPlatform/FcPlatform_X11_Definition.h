#if defined(__gnu_linux__)
#ifndef FCWINDOW_FCPLATFORM_X11_DEFINITION_H
#define FCWINDOW_FCPLATFORM_X11_DEFINITION_H

#include "FcConfig.h"
#include "FcError.h"
#include "FcPlatform_X11.h"

FCDEF FcWindow_Error_t FcPlatform_X11(FcPlatform_X11_t* pPlatform_X11, FcPlatform_X11_settings_t* pSettings) {
	Bool mFuncLoadError;
	const char* mDisplayName, * mLocale;
	FcLib_t mLib;
	Display* mDisplay;
	FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
	mLib = NULL;
	if (!pPlatform_X11 ||
		!pSettings) {
		mError = !pPlatform_X11 ? FCWINDOW_ERROR_PARAMETER_0 : FCWINDOW_ERROR_PARAMETER_1;
		FcWindow_Error("FcPlatform_X11: Incorrect parameter transmission!", NULL);
		goto gError;
	}
	mFuncLoadError = False;
	memset(pPlatform_X11, 0, sizeof(*pPlatform_X11));
#if defined(__CYGWIN__)
	mLib = FcLib("libX11-6.so");
#elif defined(__OpenBSD__) || defined(__NetBSD__)
	mLib = FcLib("libX11.so");
#else
	mLib = FcLib("libX11.so.6");
#endif

	pPlatform_X11->mXLIB.mX11 = mLib;

	if (!mLib) {
		mError = FCWINDOW_ERROR_FCLIB;
		FcWindow_Error("FcWindow: Failed to load Xlib!", NULL);
		goto gError;
	}

#define LOAD_ENTRY_POINT(cast, ptr, name) \
    mFuncLoadError = (((pPlatform_X11->mXLIB.m##ptr = (cast)FcLib_function(mLib, name).f_v_v) == NULL) || mFuncLoadError)
	LOAD_ENTRY_POINT(PFNXSUPPORTSLOCALEPROC, XSupportsLocale, FC_XLIB_XSupportsLocale);
	LOAD_ENTRY_POINT(PFNXSETLOCALEMODIFIERSPROC, XSetLocaleModifiers, FC_XLIB_XSetLocaleModifiers);
	LOAD_ENTRY_POINT(PFNXINITTHREADSPROC, XInitThreads, FC_XLIB_XInitThreads);
	LOAD_ENTRY_POINT(PFNXOPENDISPLAYPROC, XOpenDisplay, FC_XLIB_XOpenDisplay);
	LOAD_ENTRY_POINT(PFNXCCLOSEDISPLAYPROC, XCloseDisplay, FC_XLIB_XCloseDisplay);
	LOAD_ENTRY_POINT(PFNXINTERNATOMSPROC, XInternAtoms, FC_XLIB_XInternAtoms);
	LOAD_ENTRY_POINT(PFNXSETERRORHANDLERPROC, XSetErrorHandler, FC_XLIB_XSetErrorHandler);
	LOAD_ENTRY_POINT(PFNXCREATECOLORMAPPROC, XCreateColormap, FC_XLIB_XCreateColormap);
	LOAD_ENTRY_POINT(PFNXCREATEWINDOWPROC, XCreateWindow, FC_XLIB_XCreateWindow);
	LOAD_ENTRY_POINT(PFNXSETWMPROTOCOLSPROC, XSetWMProtocols, FC_XLIB_XSetWMProtocols);
	LOAD_ENTRY_POINT(PFNXCLEARWINDOWPROC, XClearWindow, FC_XLIB_XClearWindow);
	LOAD_ENTRY_POINT(PFNXMAPWINDOWPROC, XMapWindow, FC_XLIB_XMapWindow);
	LOAD_ENTRY_POINT(PFNXRAISEWINDOWPROC, XRaiseWindow, FC_XLIB_XRaiseWindow);
	LOAD_ENTRY_POINT(PFNXPENDINGPROC, XPending, FC_XLIB_XPending);
	LOAD_ENTRY_POINT(PFNXNEXTEVENTPROC, XNextEvent, FC_XLIB_XNextEvent);
	LOAD_ENTRY_POINT(PFNXUNMAPWINDOWPROC, XUnmapWindow, FC_XLIB_XUnmapWindow);
	LOAD_ENTRY_POINT(PFNXDESTROYWINDOWPROC, XDestroyWindow, FC_XLIB_XDestroyWindow);
	LOAD_ENTRY_POINT(PFNXFREECOLORMAPPROC, XFreeColormap, FC_XLIB_XFreeColormap);
	LOAD_ENTRY_POINT(PFNXSYNCPROC, XSync, FC_XLIB_XSync);
	LOAD_ENTRY_POINT(PFNXSETNORMALHINTSPROC, XSetNormalHints, FC_XLIB_XSetNormalHints);
	LOAD_ENTRY_POINT(PFNXCHECKTYPEDWINDOWEVENTPROC, XCheckTypedWindowEvent, FC_XLIB_XCheckTypedWindowEvent);
	LOAD_ENTRY_POINT(PFNXWINDOWEVENTPROC, XWindowEvent, FC_XLIB_XWindowEvent);
	LOAD_ENTRY_POINT(PFNXFREEPROC, XFree, FC_XLIB_XFree);
	LOAD_ENTRY_POINT(PFNXSENDEVENTPROC, XSendEvent, FC_XLIB_XSendEvent);
	LOAD_ENTRY_POINT(PFNXUTF8TEXTLISTTOTEXTPROPERTYPROC, Xutf8TextListToTextProperty, FC_XLIB_Xutf8TextListToTextProperty);
	LOAD_ENTRY_POINT(PFNXSETWMNAMEPROC, XSetWMName, FC_XLIB_XSetWMName);
	LOAD_ENTRY_POINT(PFNXCHANGEPROPERTYPROC, XChangeProperty, FC_XLIB_XChangeProperty);
	LOAD_ENTRY_POINT(PFNXDISPLAYKEYCODESPROC, XDisplayKeycodes, FC_XLIB_XDisplayKeycodes);
	LOAD_ENTRY_POINT(PFNXGETKEYBOARDMAPPINGPROC, XGetKeyboardMapping, FC_XLIB_XGetKeyboardMapping);
	LOAD_ENTRY_POINT(PFNXKEYSYMTOSTRINGPROC, XKeysymToString, FC_XLIB_XKeysymToString);
	LOAD_ENTRY_POINT(PFNXGETATOMNAMEPROC, XGetAtomName, FC_XLIB_XGetAtomName);
	LOAD_ENTRY_POINT(PFNXGETWINDOWPROPERTYPROC, XGetWindowProperty, FC_XLIB_XGetWindowProperty);
	LOAD_ENTRY_POINT(PFNXREFRESHKEYBOARDMAPPINGPROC, XRefreshKeyboardMapping, FC_XLIB_XRefreshKeyboardMapping);
	LOAD_ENTRY_POINT(PFNXLOOKUPKEYSYMPROC, XLookupKeysym, FC_XLIB_XLookupKeysym);
	LOAD_ENTRY_POINT(PFNXFLUSHPROC, XFlush, FC_XLIB_XFlush);
	LOAD_ENTRY_POINT(PFNXGETWINDOWATTRIBUTESPROC, XGetWindowAttributes, FC_XLIB_XGetWindowAttributes);
	LOAD_ENTRY_POINT(PFNXRMINITIALIZEPROC, XrmInitialize, FC_XLIB_XrmInitialize);
 	LOAD_ENTRY_POINT(PFNXWARPPOINTERPROC, XWarpPointer, FC_XLIB_XWarpPointer);
 	LOAD_ENTRY_POINT(PFNXDEFAULTROOTWINDOWPROC, XDefaultRootWindow, FC_XLIB_XDefaultRootWindow);

#undef LOAD_ENTRY_POINT

	mLib = FcLib("libXfixes.so.3");

	pPlatform_X11->mXCursor.mX11 = mLib;

	if (!mLib) {
		mError = FCWINDOW_ERROR_FCLIB;
		FcWindow_Error("FcWindow: Failed to load XCursor!", NULL);
		goto gError;
	}

#define LOAD_ENTRY_POINT(cast, ptr, name) \
mFuncLoadError = (((pPlatform_X11->mXCursor.m##ptr = (cast)FcLib_function(mLib, name).f_v_v) == NULL) || mFuncLoadError)
	LOAD_ENTRY_POINT(PFNXFIXESSHOWCURSORPROC, XFixesShowCursor, FC_XLIB_XFixesShowCursor);
	LOAD_ENTRY_POINT(PFNXFIXESHIDECURSORPROC, XFixesHideCursor, FC_XLIB_XFixesHideCursor);
#undef LOAD_ENTRY_POINT

	if (mFuncLoadError) {
		mError = FCWINDOW_ERROR_FCLIB;
		FcWindow_Error("FcWindow: Failed to load Xlib functions!", NULL);
		goto gError;
	}
	/*if((mLocale = setlocale(LC_ALL, "")) == NULL){
		FcError("setlocale: Cannot set locale %s!\n", mLocale);
		mError = FCERROR_CFUNCTION;
		goto gError;
	}
	if(True == XSupportsLocale()){
		if(NULL == XSetLocaleModifiers(NULL)){
			FcError("X11: Could not set locale modifiers for locale %s!\n", mLocale);
			//mError = FCWINDOW_ERROR_XLIB;
			//goto gError;
		}
	}else{
		FcError("X11: X does not support current locale!\n", NULL);
		//mError = FCWINDOW_ERROR_XLIB;
		//goto gError;
	}*/
	if (NULL == (mDisplayName = getenv("DISPLAY")))
		mDisplayName = ":0.0";
	if (pSettings->mThreads && False == XInitThreads()) {
		FcWindow_Error("X11: System isn't support threads!", NULL);
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
	if (NULL == (mDisplay = XOpenDisplay(mDisplayName))) {
		FcWindow_Error("X11: Cannot connect to X server '%s'\n", mDisplayName);
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
	pPlatform_X11->mDisplay = mDisplay;

	if (False == XInternAtoms(mDisplay, s_GL_X11_Atoms, FC_WINDOWGL_X11_REGISTERED_ATOMS, False, pPlatform_X11->mAtoms)) {
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
	//XSetErrorHandler(pPlatform_X11)(FcError_X11);

	XrmInitialize();
	return mError;
gError:
	FcPlatform_X11_free(pPlatform_X11);
	return mError;
}

FCDEF FcWindow_Error_t FcPlatform_X11_free(FcPlatform_X11_t* pPlatform_X11) {
	FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
	if (!pPlatform_X11) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		FcWindow_Error("FcPlatform_X11_free: Incorrect parameter transmission!", NULL);
		goto  gError;
	}
	if (pPlatform_X11->mDisplay)
		XCloseDisplay(pPlatform_X11->mDisplay);
	if (pPlatform_X11->mXLIB.mX11)
		FcLib_free(pPlatform_X11->mXLIB.mX11);
	if (pPlatform_X11->mXCursor.mX11)
		FcLib_free(pPlatform_X11->mXCursor.mX11);
	memset(pPlatform_X11, 0, sizeof(*pPlatform_X11));
gError:
	return mError;
}

#endif //FCWINDOW_FCPLATFORM_X11_DEFINITION_H
#endif //__linux__