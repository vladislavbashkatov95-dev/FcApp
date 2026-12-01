#if defined(__gnu_linux__)
#ifndef FCWINDOW_FCPLATFORM_X11_H
#define FCWINDOW_FCPLATFORM_X11_H

#include "FcError.h"
#include "FcConfig.h"
#include "FcLib.h"

#include "FcPlatform_X11_API.h"
#include "../FcWindowGL/FcWindowGL_X11/include/FcWindowGL_X11_Atoms.h"

extern const char* s_xlibFunctions[];

typedef struct FcPlatform_X11_t {
	struct {
		FcLib_t                     mX11;
		PFNXSUPPORTSLOCALEPROC      mXSupportsLocale;
		PFNXSETLOCALEMODIFIERSPROC  mXSetLocaleModifiers;
		PFNXINITTHREADSPROC         mXInitThreads;
		PFNXOPENDISPLAYPROC         mXOpenDisplay;
		PFNXCCLOSEDISPLAYPROC       mXCloseDisplay;
		PFNXINTERNATOMSPROC         mXInternAtoms;
		PFNXSETERRORHANDLERPROC     mXSetErrorHandler;

		PFNXCREATECOLORMAPPROC      mXCreateColormap;
		PFNXCREATEWINDOWPROC        mXCreateWindow;
		PFNXSETWMPROTOCOLSPROC      mXSetWMProtocols;
		PFNXSYNCPROC                mXSync;
		PFNXCLEARWINDOWPROC         mXClearWindow;
		PFNXMAPWINDOWPROC           mXMapWindow;
		PFNXRAISEWINDOWPROC         mXRaiseWindow;
		PFNXPENDINGPROC             mXPending;
		PFNXNEXTEVENTPROC           mXNextEvent;
		PFNXUNMAPWINDOWPROC         mXUnmapWindow;
		PFNXDESTROYWINDOWPROC       mXDestroyWindow;
		PFNXFREECOLORMAPPROC        mXFreeColormap;
		PFNXSETNORMALHINTSPROC      mXSetNormalHints;
		PFNXCHECKTYPEDWINDOWEVENTPROC   mXCheckTypedWindowEvent;
		PFNXWINDOWEVENTPROC             mXWindowEvent;
		PFNXFREEPROC                    mXFree;
		PFNXSENDEVENTPROC               mXSendEvent;
		PFNXUTF8TEXTLISTTOTEXTPROPERTYPROC mXutf8TextListToTextProperty;
		PFNXSETWMNAMEPROC                   mXSetWMName;
		PFNXCHANGEPROPERTYPROC              mXChangeProperty;
		PFNXDISPLAYKEYCODESPROC             mXDisplayKeycodes;
		PFNXGETKEYBOARDMAPPINGPROC          mXGetKeyboardMapping;
		PFNXKEYSYMTOSTRINGPROC              mXKeysymToString;
		PFNXGETATOMNAMEPROC                 mXGetAtomName;
		PFNXGETWINDOWPROPERTYPROC           mXGetWindowProperty;
		PFNXREFRESHKEYBOARDMAPPINGPROC      mXRefreshKeyboardMapping;
		PFNXLOOKUPKEYSYMPROC                mXLookupKeysym;
		PFNXFLUSHPROC                       mXFlush;
		PFNXGETWINDOWATTRIBUTESPROC			mXGetWindowAttributes;
		PFNXRMINITIALIZEPROC 				mXrmInitialize;

		PFNXWARPPOINTERPROC 				mXWarpPointer;
		PFNXDEFAULTROOTWINDOWPROC			mXDefaultRootWindow;
	} mXLIB;
	struct {
		FcLib_t                     mX11;
		PFNXFIXESHIDECURSORPROC				mXFixesHideCursor;
		PFNXFIXESSHOWCURSORPROC				mXFixesShowCursor;
	} mXCursor;
	Display* mDisplay;
	Atom                        mAtoms[FC_WINDOWGL_X11_REGISTERED_ATOMS];
}FcPlatform_X11_t;

typedef struct FcPlatform_X11_settings_t {
	int mThreads : 1;
}FcPlatform_X11_settings_t;

FCDEF FcWindow_Error_t FcPlatform_X11(FcPlatform_X11_t* pPlatform_X11, FcPlatform_X11_settings_t* pSettings);
FCDEF FcWindow_Error_t FcPlatform_X11_free(FcPlatform_X11_t* pPlatform_X11);

#endif //FCWINDOW_FCPLATFORM_X11_H
#endif //linux
