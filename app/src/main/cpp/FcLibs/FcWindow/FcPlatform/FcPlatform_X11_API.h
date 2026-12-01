#if defined(__gnu_linux__)

#ifndef FCWINDOW_FCPLATFORM_X11_API_H
#define FCWINDOW_FCPLATFORM_X11_API_H
//libX11-dev
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
#include <X11/Xatom.h>
#include <X11/keysymdef.h>
#include <X11/Xresource.h>
//#include <X11/XKBlib.h>
//libxcomposite-dev
#include <X11/extensions/Xfixes.h>

#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef APIENTRYP
#define APIENTRYP APIENTRY *
#endif
typedef char* (APIENTRYP PFNXGETATOMNAMEPROC)(
	Display*		/* display */,
	Atom		/* atom */
	);
typedef int (APIENTRYP PFNXFLUSHPROC)(
        Display*		/* display */
);
typedef char* (APIENTRYP PFNXKEYSYMTOSTRINGPROC)(
	KeySym		/* keysym */
	);
typedef KeySym* (APIENTRYP PFNXGETKEYBOARDMAPPINGPROC)(
	Display*		/* display */,
#if NeedWidePrototypes
	unsigned int	/* first_keycode */,
#else
	KeyCode		/* first_keycode */,
#endif
	int			/* keycode_count */,
	int*		/* keysyms_per_keycode_return */
	);
typedef int (APIENTRYP PFNXDISPLAYKEYCODESPROC)(
	Display*		/* display */,
	int*		/* min_keycodes_return */,
	int*		/* max_keycodes_return */
	);
typedef Bool(APIENTRYP PFNXSUPPORTSLOCALEPROC) (void);
typedef char* (APIENTRYP PFNXSETLOCALEMODIFIERSPROC)(const char*);
typedef int (APIENTRYP PFNXCCLOSEDISPLAYPROC)(Display*);
typedef Display* (APIENTRYP PFNXOPENDISPLAYPROC)(_Xconst char*);
typedef Status(APIENTRYP PFNXINITTHREADSPROC)(void);
typedef Status(APIENTRYP PFNXINTERNATOMSPROC)(Display*, _Xconst char**, int, Bool, Atom*);
typedef XErrorHandler(APIENTRYP PFNXSETERRORHANDLERPROC)(XErrorHandler);
typedef Status(APIENTRYP PFNXSETWMPROTOCOLSPROC)(
	Display*		/* display */,
	Window		/* w */,
	Atom*		/* protocols */,
	int			/* count */
	);
typedef Window(APIENTRYP PFNXCREATEWINDOWPROC)(
	Display*		/* display */,
	Window		/* parent */,
	int			/* x */,
	int			/* y */,
	unsigned int	/* width */,
	unsigned int	/* height */,
	unsigned int	/* border_width */,
	int			/* depth */,
	unsigned int	/* class */,
	Visual*		/* visual */,
	unsigned long	/* valuemask */,
	XSetWindowAttributes*	/* attributes */
	);
typedef Colormap(APIENTRYP PFNXCREATECOLORMAPPROC)(
	Display*		/* display */,
	Window		/* w */,
	Visual*		/* visual */,
	int			/* alloc */
	);
typedef int (APIENTRYP PFNXSYNCPROC)(
	Display*		/* display */,
	Bool		/* discard */
	);
typedef int (APIENTRYP PFNXCLEARWINDOWPROC)(
	Display*		/* display */,
	Window		/* w */
	);
typedef int (APIENTRYP PFNXMAPWINDOWPROC)(
	Display*		/* display */,
	Window		/* w */
	);
typedef int (APIENTRYP PFNXRAISEWINDOWPROC)(
	Display*		/* display */,
	Window		/* w */
	);
typedef int (APIENTRYP PFNXPENDINGPROC)(
	Display*		/* display */
	);
typedef int (APIENTRYP PFNXNEXTEVENTPROC)(
	Display*		/* display */,
	XEvent*		/* event_return */
	);
typedef int (APIENTRYP PFNXUNMAPWINDOWPROC)(
	Display*		/* display */,
	Window		/* w */
	);
typedef int (APIENTRYP PFNXDESTROYWINDOWPROC)(
	Display*		/* display */,
	Window		/* w */
	);
typedef int (APIENTRYP PFNXFREECOLORMAPPROC)(
	Display*		/* display */,
	Colormap		/* colormap */
	);
typedef int (APIENTRYP PFNXSETNORMALHINTSPROC)(
	Display*		/* display */,
	Window		/* w */,
	XSizeHints*		/* hints */
	);
typedef Bool(APIENTRYP PFNXCHECKTYPEDWINDOWEVENTPROC)(
	Display*		/* display */,
	Window		/* w */,
	int			/* event_type */,
	XEvent*		/* event_return */
	);
typedef int (APIENTRYP PFNXWINDOWEVENTPROC)(
	Display*		/* display */,
	Window		/* w */,
	long		/* event_mask */,
	XEvent*		/* event_return */
	);
typedef int (APIENTRYP PFNXFREEPROC)(
	void*		/* data */
	);
typedef Status(APIENTRYP PFNXSENDEVENTPROC)(
	Display*		/* display */,
	Window		/* w */,
	Bool		/* propagate */,
	long		/* event_mask */,
	XEvent*		/* event_send */
	);
typedef int (APIENTRYP PFNXUTF8TEXTLISTTOTEXTPROPERTYPROC)(
	Display* display,
	char** list,
	int			count,
	XICCEncodingStyle	style,
	XTextProperty* text_prop_return
	);
typedef void (APIENTRYP PFNXSETWMNAMEPROC)(
	Display*		/* display */,
	Window		/* w */,
	XTextProperty*	/* text_prop */
	);
typedef int (APIENTRYP PFNXCHANGEPROPERTYPROC)(
	Display*		/* display */,
	Window		/* w */,
	Atom		/* property */,
	Atom		/* type */,
	int			/* format */,
	int			/* mode */,
	_Xconst unsigned char*	/* data */,
	int			/* nelements */
	);
typedef int (APIENTRYP PFNXGETWINDOWPROPERTYPROC)(
	Display*		/* display */,
	Window		/* w */,
	Atom		/* property */,
	long		/* long_offset */,
	long		/* long_length */,
	Bool		/* delete */,
	Atom		/* req_type */,
	Atom*		/* actual_type_return */,
	int*		/* actual_format_return */,
	unsigned long*	/* nitems_return */,
	unsigned long*	/* bytes_after_return */,
	unsigned char**	/* prop_return */
	);
typedef int (APIENTRYP PFNXREFRESHKEYBOARDMAPPINGPROC)(
	XMappingEvent*	/* event_map */
	);
typedef KeySym(APIENTRYP PFNXLOOKUPKEYSYMPROC)(
	XKeyEvent*		/* key_event */,
	int			/* index */
	);
typedef Status(APIENTRYP PFNXGETWINDOWATTRIBUTESPROC)(Display *display,
      Window w,
      XWindowAttributes *window_attributes_return);

typedef void (APIENTRYP PFNXRMINITIALIZEPROC)();

typedef void (APIENTRYP PFNXFIXESHIDECURSORPROC) (Display *dpy, Window win);
typedef void (APIENTRYP PFNXFIXESSHOWCURSORPROC) (Display *dpy, Window win);
typedef int (APIENTRYP PFNXWARPPOINTERPROC) (Display *display, Window src_w, Window dest_w, int src_x, int src_y, unsigned int src_width, unsigned int src_height, int dest_x, int dest_y); 
typedef Window (APIENTRYP PFNXDEFAULTROOTWINDOWPROC)(Display *display);

#define XSupportsLocale         pPlatform_X11->mXLIB.mXSupportsLocale
#define XSetLocaleModifiers     pPlatform_X11->mXLIB.mXSetLocaleModifiers
#define XInitThreads            pPlatform_X11->mXLIB.mXInitThreads
#define XOpenDisplay            pPlatform_X11->mXLIB.mXOpenDisplay
#define XCloseDisplay           pPlatform_X11->mXLIB.mXCloseDisplay
#define XInternAtoms            pPlatform_X11->mXLIB.mXInternAtoms
#define XSetErrorHandler        pPlatform_X11->mXLIB.mXSetErrorHandler
#define XSetWMProtocols         pPlatform_X11->mXLIB.mXSetWMProtocols
#define XCreateWindow           pPlatform_X11->mXLIB.mXCreateWindow
#define XCreateColormap         pPlatform_X11->mXLIB.mXCreateColormap
#define XSync                   pPlatform_X11->mXLIB.mXSync
#define XClearWindow            pPlatform_X11->mXLIB.mXClearWindow
#define XMapWindow              pPlatform_X11->mXLIB.mXMapWindow
#define XRaiseWindow            pPlatform_X11->mXLIB.mXRaiseWindow
#define XPending                pPlatform_X11->mXLIB.mXPending
#define XNextEvent              pPlatform_X11->mXLIB.mXNextEvent
#define XUnmapWindow            pPlatform_X11->mXLIB.mXUnmapWindow
#define XDestroyWindow          pPlatform_X11->mXLIB.mXDestroyWindow
#define XFreeColormap           pPlatform_X11->mXLIB.mXFreeColormap
#define XSetNormalHints         pPlatform_X11->mXLIB.mXSetNormalHints
#define XCheckTypedWindowEvent  pPlatform_X11->mXLIB.mXCheckTypedWindowEvent
#define XWindowEvent            pPlatform_X11->mXLIB.mXWindowEvent
#define XFlush                          pPlatform_X11->mXLIB.mXFlush
#define XFree                           pPlatform_X11->mXLIB.mXFree
#define XSendEvent                      pPlatform_X11->mXLIB.mXSendEvent
#define Xutf8TextListToTextProperty     pPlatform_X11->mXLIB.mXutf8TextListToTextProperty
#define XSetWMName                      pPlatform_X11->mXLIB.mXSetWMName
#define XChangeProperty                 pPlatform_X11->mXLIB.mXChangeProperty
#define XDisplayKeycodes                pPlatform_X11->mXLIB.mXDisplayKeycodes
#define XGetKeyboardMapping             pPlatform_X11->mXLIB.mXGetKeyboardMapping
#define XKeysymToString                 pPlatform_X11->mXLIB.mXKeysymToString
#define XGetAtomName                    pPlatform_X11->mXLIB.mXGetAtomName
#define XGetWindowProperty              pPlatform_X11->mXLIB.mXGetWindowProperty
#define XRefreshKeyboardMapping         pPlatform_X11->mXLIB.mXRefreshKeyboardMapping
#define XLookupKeysym                   pPlatform_X11->mXLIB.mXLookupKeysym
#define XGetWindowAttributes			pPlatform_X11->mXLIB.mXGetWindowAttributes
#define XrmInitialize					pPlatform_X11->mXLIB.mXrmInitialize
#define XWarpPointer 					pPlatform_X11->mXLIB.mXWarpPointer
#define XDefaultRootWindow				pPlatform_X11->mXLIB.mXDefaultRootWindow
#define XFixesHideCursor				pPlatform_X11->mXCursor.mXFixesHideCursor
#define XFixesShowCursor				pPlatform_X11->mXCursor.mXFixesShowCursor

#define FC_XLIB_XSupportsLocale             s_xlibFunctions[0]
#define FC_XLIB_XSetLocaleModifiers         s_xlibFunctions[1]
#define FC_XLIB_XInitThreads                s_xlibFunctions[2]
#define FC_XLIB_XOpenDisplay                s_xlibFunctions[3]
#define FC_XLIB_XCloseDisplay               s_xlibFunctions[4]
#define FC_XLIB_XInternAtoms                s_xlibFunctions[5]
#define FC_XLIB_XSetErrorHandler            s_xlibFunctions[6]
#define FC_XLIB_XCreateColormap             s_xlibFunctions[7]
#define FC_XLIB_XCreateWindow               s_xlibFunctions[8]
#define FC_XLIB_XSetWMProtocols             s_xlibFunctions[9]
#define FC_XLIB_XClearWindow                s_xlibFunctions[10]
#define FC_XLIB_XMapWindow                  s_xlibFunctions[11]
#define FC_XLIB_XRaiseWindow                s_xlibFunctions[12]
#define FC_XLIB_XPending                    s_xlibFunctions[13]
#define FC_XLIB_XNextEvent                  s_xlibFunctions[14]
#define FC_XLIB_XUnmapWindow                s_xlibFunctions[15]
#define FC_XLIB_XDestroyWindow              s_xlibFunctions[16]
#define FC_XLIB_XFreeColormap               s_xlibFunctions[17]
#define FC_XLIB_XSync                       s_xlibFunctions[18]
#define FC_XLIB_XSetNormalHints             s_xlibFunctions[19]
#define FC_XLIB_XCheckTypedWindowEvent      s_xlibFunctions[20]
#define FC_XLIB_XWindowEvent                s_xlibFunctions[21]
#define FC_XLIB_XFree                       s_xlibFunctions[22]
#define FC_XLIB_XSendEvent                  s_xlibFunctions[23]
#define FC_XLIB_Xutf8TextListToTextProperty s_xlibFunctions[24]
#define FC_XLIB_XSetWMName                  s_xlibFunctions[25]
#define FC_XLIB_XChangeProperty             s_xlibFunctions[26]
#define FC_XLIB_XDisplayKeycodes            s_xlibFunctions[27]
#define FC_XLIB_XGetKeyboardMapping         s_xlibFunctions[28]
#define FC_XLIB_XKeysymToString             s_xlibFunctions[29]
#define FC_XLIB_XGetAtomName                s_xlibFunctions[30]
#define FC_XLIB_XGetWindowProperty          s_xlibFunctions[31]
#define FC_XLIB_XRefreshKeyboardMapping     s_xlibFunctions[32]
#define FC_XLIB_XLookupKeysym               s_xlibFunctions[33]
#define FC_XLIB_XFlush                      s_xlibFunctions[34]
#define FC_XLIB_XGetWindowAttributes		s_xlibFunctions[35]
#define FC_XLIB_XrmInitialize				s_xlibFunctions[36]
#define FC_XLIB_XFixesHideCursor			s_xlibFunctions[37]
#define FC_XLIB_XFixesShowCursor			s_xlibFunctions[38]
#define FC_XLIB_XWarpPointer 				s_xlibFunctions[39]
#define FC_XLIB_XDefaultRootWindow			s_xlibFunctions[40]

#endif //FCWINDOW_FCPLATFORM_X11_API_H
#endif //__linux__
