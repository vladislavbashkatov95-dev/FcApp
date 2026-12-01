
#if defined(__gnu_linux__)

#include "include/FcWindowGL_X11_Unicode.h"
#ifndef WINDOWS_X11_FCX11_WINDOW_DEFINITION_H
#define WINDOWS_X11_FCX11_WINDOW_DEFINITION_H

//extern void glVertex3f( GLfloat x, GLfloat y, GLfloat z);
//void glBegin(GLenum mode);
//void glEnd(void);

FCDEF FcWindow_Error_t FcWindowGL_X11_initKeyboard(FcWindowGL_X11_t* pWindow, unsigned offsetCode);
FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_setErrorFunction(FcWindowGL_X11_t* pWindow, int (*pFunction)(size_t error, void* data), void* data);
FCDEF FcWindow_Error_t FcWindowGL_X11_printPropertyName(FcPlatform_X11_t* pPlatform_X11, Display* display, Window window, Atom atom) {
	unsigned char* prop_return;
	int mResult, actual_format_return;
	Atom mProperty, actual_type_return;
	unsigned long bytes_after_return, nitems_return, i;
	printf("-----GET_PROPERTY_VALUE-------\n");
	printf("\tName property: %s\n", XGetAtomName(display, atom));
	mResult = XGetWindowProperty(display, window, atom, 0,   /* long_offset */
		(~0L),  /* long_length */
		False,  /* delete */
		AnyPropertyType,    /* req_type */
		&actual_type_return,
		&actual_format_return,
		&nitems_return, &bytes_after_return, &prop_return);
	if (mResult == Success) {
		printf("\tActual Type: %s\n", XGetAtomName(display, actual_type_return));
		printf("\tProperty format: %d\n", actual_format_return);
		printf("\tByte after return: %ld\n", bytes_after_return);
		printf("\tNumber items returned: %lu\n", nitems_return);

		if (actual_type_return == XA_ATOM && actual_format_return == 32)
			for (i = 0; i < nitems_return; i++) {
				printf("\t\tprop return: %s \n", XGetAtomName(display, ((Atom*)prop_return)[i]));
			}
		else {
			for (i = 0; i < nitems_return; i++)
				printf("%u\t", ((unsigned*)prop_return)[i]);
			printf("\n");
		}
	}
	printf("-----END OF GET_PROPERTY_VALUE-------\n");
	XFree(prop_return);
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF void FcWindowGL_draw_X11(FcWindowGL_X11_t* pWindow,
	void* data_0,
	void* data_1,
	void* data_2) {
	FcPlatform_GL_t* pPlatform_GL = pWindow->mPlatform_GL;
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	float time = (float)clock() / CLOCKS_PER_SEC;
	glClearColor(time, time, time, 0);
	//glBegin(GL_TRIANGLES);
	//glVertex3f(0.5, 1.0, 0.5);
	//glVertex3f(0.0, 1.0, 0.0);
	//glVertex3f(0.5, 0.0, 0.5);
	//glEnd();
	pWindow->mDraw(pWindow, pWindow->mDrawData[0], pWindow->mDrawData[1], pWindow->mDrawData[2]);
	pWindow->mPlatform_GL->mGLX.mglXSwapBuffers(pWindow->mPlatform_X11->mDisplay, pWindow->mContext.mContext.mWindow);
	//glSwapBuffers(pWindow);
}

FCDEF FcWindow_Error_t FcWindowGL_WINAPI_GraphicsQueue_setErrorFunction(FcWindowGL_X11_t* pWindow, 
	int (*pFunction)(size_t error, void* data),
 	void* data) {
	return pWindow ? FcWindowGL_DrawQueue_setErrorFunction(&pWindow->mDrawQueue, pFunction, data) : FCWINDOW_ERROR_PARAMETER_0;
}

FCDEF size_t FcWindowGL_getMouse_Y_X11(FcWindowGL_X11_t* pWindow){
	return pWindow ? pWindow->mMouseY : 0;
}


FCDEF size_t FcWindowGL_getMouse_X_X11(FcWindowGL_X11_t* pWindow){
	
	return pWindow ? pWindow->mMouseX : 0;
}

FCDEF FcPlatform_GL_t* FcWindowGL_X11_getPlatform_GL(FcWindowGL_X11_t* pWindow){
	return pWindow ? pWindow->mPlatform_GL : NULL;
}

FCDEF FcWindow_Error_t FcWindowGL_resize_X11_DrawQueue(void* pWindow) {
	FcWindowGL_X11_t* mWindow;
	FcWindow_Error_t mError;
	GLsizei mWidth, mHeight;
	FcPlatform_GL_t* pPlatform_GL;
	if (!pWindow){
	    mError =  FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
	mWindow = (FcWindowGL_X11_t*)pWindow;
	pPlatform_GL = mWindow->mPlatform_GL;
	mWidth = (GLsizei)mWindow->mWidth;
	mHeight = (GLsizei)mWindow->mHeight;
	glViewport(0, 0, mWidth, mHeight);
gError:

	return mError;
}

FCDEF void FcWindowGL_resize_X11(unsigned int width,
	unsigned int height,
	void* pWindow,
	void* data_0) {
	FcAlgo_ProducerConsumer_Data_t mData;
	mData.id = e_FcAlgo_callFunction_fp;
	mData.s0.p_v = FcWindowGL_resize_X11_DrawQueue;
	mData.s1.v = pWindow;
	mData.s2.v = NULL;
	FcWindowGL_DrawQueue_push(&((FcWindowGL_X11_t*)pWindow)->mDrawQueue, &mData);
	//FcAlgo_threadProducer(, mData);//add error code
}

FCDEF void* FcWindowGL_drawEmpty_X11(FcWindowGL_X11_t* pWindow, void* data0, void* data1, void* data2) {
	return NULL;
}

FCDEF void FcWindowGL_CallbackResize(unsigned v0, unsigned v1, void* p0, void* p1) {
}

FCDEF void FcWindowGL_CallbackKeyboard(unsigned int keyCode,
	unsigned int keyEvent,
	void* data_1,
	void* data_2) {
}

FCDEF void FcWindowGL_CallbackMouse(unsigned int x,
	unsigned int y,
	unsigned int touchKeyCode,
	void* data_0) {
}

FCDEF FcWindow_Error_t FcWindowGL_X11_DrawQueue_init(void* pConfig, void* pWindow) {
	FcWindowGL_X11_t* mWindow;
	FcGLX_Context_Options_t* mConfig;
	FcPlatform_X11_t* pPlatform_X11;
	FcPlatform_GL_t* pPlatform_GL;
    XEvent xev;
	GLint mFlags;
	FcWindow_Error_t mError;

	mWindow = (FcWindowGL_X11_t*)pWindow;
	mConfig = (FcGLX_Context_Options_t*)pConfig;

	pPlatform_X11 = mWindow->mPlatform_X11;
	pPlatform_GL = mWindow->mPlatform_GL;

	mError = FcGLX_Context(pPlatform_GL, &mWindow->mContext.mContext, mConfig);
	if (mError)
		goto gError;
	printf("%s\n", glGetString(GL_VENDOR));
	printf("%s\n", glGetString(GL_RENDERER));
	printf("%s\n", glGetString(GL_VERSION));
	printf("%s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	glGetIntegerv(GL_CONTEXT_FLAGS, &mFlags);
	if (mFlags & GL_CONTEXT_FLAG_DEBUG_BIT) {
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback(glCallback, NULL);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
	}

	if (mConfig->mVisual) {
		XFree(mConfig->mVisual);
		mConfig->mVisual = 0;
	}
	return mError;
gError:

	xev.xclient.type = ClientMessage;
	xev.xclient.serial = 0;
	xev.xclient.send_event = True;
	xev.xclient.display = pPlatform_X11->mDisplay;
	xev.xclient.window = mWindow->mWindow;
	xev.xclient.message_type = FC_X11_ATOM_WM_PROTOCOLS(pPlatform_X11);
	xev.xclient.format = 32;
	xev.xclient.data.l[0] = FC_X11_ATOM_WM_GL_ERROR(pPlatform_X11);
	xev.xclient.data.l[1] = mError;
	xev.xclient.data.l[2] = 0;
	XSendEvent(pPlatform_X11->mDisplay, mWindow->mWindow, False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
	XFlush(pPlatform_X11->mDisplay);
	return mError;
}

FCDEF int FcWindowGL_X11_callback_error(size_t error, void* pWindow) {
    FcPlatform_X11_t* pPlatform_X11;
    XEvent xev;
    //FcWindow_Error_t mWindowError;
    FcWindowGL_X11_t* mWindow = (FcWindowGL_X11_t*)pWindow;


    pPlatform_X11 = mWindow->mPlatform_X11;
    xev.xclient.type = ClientMessage;
    xev.xclient.serial = 0;
    xev.xclient.send_event = True;
    xev.xclient.display = mWindow->mPlatform_X11->mDisplay;
    xev.xclient.window = mWindow->mWindow;
    xev.xclient.message_type = FC_X11_ATOM_WM_PROTOCOLS(mWindow->mPlatform_X11);
    xev.xclient.format = 32;
    xev.xclient.data.l[0] = FC_X11_ATOM_WM_GL_ERROR(mWindow->mPlatform_X11);
    xev.xclient.data.l[1] = error;
    xev.xclient.data.l[2] = 0;
    XSendEvent(pPlatform_X11->mDisplay, mWindow->mWindow, False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
    XFlush(pPlatform_X11->mDisplay);
    //FcWindowGL_DrawQueue_Queue_free(&mWindow->mDrawQueue);

    return error;
}

FCDEF void FcWindowGL_X11_DrawQueue_free(FcWindowGL_X11_t* pWindow) {
	XEvent xev;
	FcWindow_Error_t mError;
	FcPlatform_X11_t* pPlatform_X11 = pWindow->mPlatform_X11;
	mError = FcGL_Context_Window_Native_free(pWindow->mPlatform_GL, &pWindow->mContext);
	if (mError)
		goto gError;
    return;
gError:

	xev.xclient.type = ClientMessage;
	xev.xclient.serial = 0;
	xev.xclient.send_event = True;
	xev.xclient.display = pWindow->mPlatform_X11->mDisplay;
	xev.xclient.window = pWindow->mWindow;
	xev.xclient.message_type = FC_X11_ATOM_WM_PROTOCOLS(pWindow->mPlatform_X11);
	xev.xclient.format = 32;
	xev.xclient.data.l[0] = FC_X11_ATOM_WM_GL_ERROR(pWindow->mPlatform_X11);
	xev.xclient.data.l[1] = mError;
	xev.xclient.data.l[2] = 0;
	XSendEvent(pWindow->mPlatform_X11->mDisplay, pWindow->mWindow, False, SubstructureRedirectMask | SubstructureNotifyMask, &xev);
}

FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Adaptive(FcWindowGL_X11_t* pWindow) {
	FcWindow_Error_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_vSync_Adaptive_pWindow_NULL;
		goto gError;
	}
	mError = FcGL_vSync_Adaptive(pWindow->mPlatform_GL, &pWindow->mContext, &pWindow->mConfig);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Enable(FcWindowGL_X11_t* pWindow) {
	FcWindow_Error_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_vSync_Enable_pWindow_NULL;
		goto gError;
	}
	mError = FcGL_vSync_Enable(pWindow->mPlatform_GL, &pWindow->mContext, &pWindow->mConfig);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Disable(FcWindowGL_X11_t* pWindow) {
	FcWindow_Error_t mError;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_vSync_Disable_pWindow_NULL;
		goto gError;
	}
	mError = FcGL_vSync_Disable(pWindow->mPlatform_GL, &pWindow->mContext, &pWindow->mConfig);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_hideCursor(FcWindowGL_X11_t* pWindow) {
	FcWindow_Error_t mError;
	FcPlatform_X11_t* pPlatform_X11;
	mError = FCWINDOW_ERROR_NOERROR;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_hideCursor_pWindow_NULL;
		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	XFixesHideCursor(pWindow->mPlatform_X11->mDisplay, pWindow->mWindow);
	gError:
	return mError;
}


FCDEF FcWindow_Error_t FcWindowGL_X11_setCursorPosition(FcWindowGL_X11_t* pWindow, size_t x, size_t y){
	FcWindow_Error_t mError;
	FcPlatform_X11_t* pPlatform_X11;
	if (!pWindow) {
		mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_setCursorPosition_pWindow_NULL;
		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	XWarpPointer(pWindow->mPlatform_X11->mDisplay, None, XDefaultRootWindow(pWindow->mPlatform_X11->mDisplay), 0, 0, 0, 0, x, y);
	gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11(FcPlatform_X11_t* pPlatform_X11, FcPlatform_GL_t* pPlatform_GL, FcWindowGL_X11_t* pWindow, FcWindow_config_t* pConfig) {
	FcWindow_Error_t mError;
	Display* mDisplay;
	FcAlgo_ProducerConsumer_Data_t  mData;
	XSetWindowAttributes            mAttrib;
	Window                          mRootWindow;
	XSizeHints                      mHints;
	FcGLX_Context_Window_Settings_t mSettings;

	Status mStatus;
	int mX, mY, mScreenId;
	unsigned long mWindowAttrib;
	unsigned mWidth, mHeight;
	if (!pPlatform_X11 ||
		!pPlatform_GL ||
		!pWindow ||
		!pConfig ||
		pConfig->mWidth == 0 ||
		pConfig->mHeight == 0) {
		if (!pConfig) mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_pConfig_NULL;
		if (!pWindow) mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_pWindow_NULL;
		if (!pPlatform_GL) mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_pPlatform_GL_NULL;
		if (!pPlatform_X11) mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_pPlatform_X11_NULL;

		goto gError;
	}
	memset(pWindow, 0, sizeof(*pWindow));
	memset(&mAttrib, 0, sizeof(XSetWindowAttributes));
	memset(&mHints, 0, sizeof(XSizeHints));
	mDisplay = pPlatform_X11->mDisplay;
	mX = (int)pConfig->mX;
	mY = (int)pConfig->mY;
	mWidth = (unsigned)pConfig->mWidth;
	mHeight = (unsigned)pConfig->mHeight;
	mScreenId = DefaultScreen(mDisplay);
	mRootWindow = RootWindow(mDisplay, mScreenId);

	mSettings.mDisplay = mDisplay;
	mSettings.mScreenID = mScreenId;
	mSettings.mWindow = &pWindow->mWindow;
	mSettings.mMajor =  4;
	mSettings.mMinor = 3;
	mSettings.mRedBits = 4;
	mSettings.mGreenBits = 4;
	mSettings.mBlueBits = 4;
	mSettings.mAlphaBits = 4;
	mSettings.mDepthBits = DefaultDepth(mDisplay, mScreenId);
	mSettings.mStencilBits = 0;
	mSettings.mAccumRedBits = 0;
	mSettings.mAccumGreenBits = 0;
	mSettings.mAccumBlueBits = 0;
	mSettings.mAccumAlphaBits = 0;
	mSettings.mAuxBuffers = 0;
	mSettings.mSamples = 0;
	mSettings.mStereo = false;
	mSettings.mDebug = true;
	mSettings.sRGB = true;
	mSettings.mDoublebuffer = true;
	mSettings.mTransparent = false;

	mHints.flags = PPosition | PSize;
	mHints.x = mX;
	mHints.y = mY;
	mHints.width = (int)mWidth;
	mHints.height = (int)mHeight;

	mError = FcGLX_Window_Options(pPlatform_GL, &mSettings, &pWindow->mConfig.mOptions);
	if (mError) {
		goto gError;
	}

	pWindow->mPlatform_GL = pPlatform_GL;
	pWindow->mPlatform_X11 = pPlatform_X11;
	pWindow->mColormap = XCreateColormap(mDisplay, mRootWindow,
		pWindow->mConfig.mOptions.mVisual->visual, AllocNone);

	mAttrib.background_pixmap = None;
	mAttrib.background_pixel = ParentRelative;
	mAttrib.border_pixmap = CopyFromParent;
	mAttrib.border_pixel = ParentRelative;
	mAttrib.bit_gravity = ForgetGravity;
	mAttrib.win_gravity = NorthWestGravity;
	mAttrib.backing_store = NotUseful;
	mAttrib.backing_planes = True;
	mAttrib.backing_pixel = True;
	mAttrib.save_under = False;

	mAttrib.event_mask = KeyPressMask;
	mAttrib.event_mask |= KeyReleaseMask;
	mAttrib.event_mask |= ButtonPressMask;
	mAttrib.event_mask |= ButtonReleaseMask;
	mAttrib.event_mask |= EnterWindowMask;
	//mAttrib.event_mask |= LeaveWindowMask;
	mAttrib.event_mask |= PointerMotionMask;
	//mAttrib.event_mask |= PointerMotionHintMask;
	//mAttrib.event_mask |= Button1MotionMask;
	//mAttrib.event_mask |= Button2MotionMask;
	//mAttrib.event_mask |= Button3MotionMask;
	//mAttrib.event_mask |= Button4MotionMask;
	//mAttrib.event_mask |= Button5MotionMask;
	mAttrib.event_mask |= ButtonMotionMask;
	mAttrib.event_mask |= KeymapStateMask;
	mAttrib.event_mask |= ExposureMask;
	mAttrib.event_mask |= VisibilityChangeMask;
	mAttrib.event_mask |= StructureNotifyMask;
	mAttrib.event_mask |= SubstructureNotifyMask;
	mAttrib.event_mask |= SubstructureRedirectMask;
	//mAttrib.event_mask |= FocusChangeMask;
	mAttrib.event_mask |= PropertyChangeMask;
	//mAttrib.event_mask |= ColormapChangeMask;
	//mAttrib.event_mask |= OwnerGrabButtonMask;

	mAttrib.do_not_propagate_mask = False;
	mAttrib.override_redirect = False;
	mAttrib.colormap = pWindow->mColormap;
	mAttrib.cursor = None;

	mWindowAttrib = mAttrib.background_pixmap ? CWBackPixmap : None;
	mWindowAttrib |= mAttrib.background_pixel ? CWBackPixel : None;
	mWindowAttrib |= mAttrib.border_pixmap ? CWBorderPixmap : None;
	mWindowAttrib |= mAttrib.border_pixel ? CWBorderPixel : None;
	mWindowAttrib |= mAttrib.bit_gravity ? CWBitGravity : None;
	mWindowAttrib |= mAttrib.win_gravity ? CWWinGravity : None;
	mWindowAttrib |= mAttrib.backing_store ? CWBackingStore : None;
	mWindowAttrib |= mAttrib.backing_planes ? CWBackingPlanes : None;
	mWindowAttrib |= mAttrib.backing_pixel ? CWBackingPixel : None;
	mWindowAttrib |= mAttrib.override_redirect ? CWOverrideRedirect : None;
	mWindowAttrib |= mAttrib.save_under ? CWSaveUnder : None;
	mWindowAttrib |= mAttrib.event_mask ? CWEventMask : None;
	mWindowAttrib |= mAttrib.do_not_propagate_mask ? CWDontPropagate : None;
	mWindowAttrib |= mAttrib.colormap ? CWColormap : None;
	mWindowAttrib |= mAttrib.cursor ? CWCursor : None;

	pWindow->mWindow = XCreateWindow(mDisplay, mRootWindow, mX, mY, mWidth, mHeight, 0,
		pWindow->mConfig.mOptions.mVisual->depth, InputOutput,
		pWindow->mConfig.mOptions.mVisual->visual, mWindowAttrib, &mAttrib);
	if (!pWindow->mWindow) {
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
	mStatus = XSetWMProtocols(mDisplay, pWindow->mWindow, pPlatform_X11->mAtoms, 2);
	if (mStatus == False) {
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
	mStatus = XSetNormalHints(mDisplay, pWindow->mWindow, &mHints);
	if (mStatus == False) {
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}

	FcWindowGL_X11_setCallbackResizeWindow(pWindow, FcWindowGL_CallbackResize, pWindow, NULL);
	FcWindowGL_X11_setCallbackMouse(pWindow, FcWindowGL_CallbackMouse, NULL);
	FcWindowGL_X11_setCallbackKeyboard(pWindow, FcWindowGL_CallbackKeyboard, NULL, NULL);
	FcWindowGL_X11_setDraw(pWindow, FcWindowGL_drawEmpty_X11, NULL, NULL, NULL);

	mError = FcWindowGL_DrawQueue(&pWindow->mDrawQueue);
	if (mError) {
		goto gError;
	}
	mData.id = e_FcAlgo_callFunction_fpp;
	mData.s0.p_vv = FcWindowGL_X11_DrawQueue_init;
	mData.s1.v = &pWindow->mConfig;
	mData.s2.v = pWindow;
	mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
	if (mError) {
		goto gError;
	}

    mError = FcWindowGL_X11_GraphicsQueue_setErrorFunction(pWindow, FcWindowGL_X11_callback_error, pWindow);
    if (mError)
        goto gError;
	XSync(mDisplay, True);

	pWindow->mWidth = mWidth;
	pWindow->mHeight = mHeight;

	return mError;
gError:
	FcWindowGL_X11_free(pWindow);
	FcGLX_Window_Options_free(pPlatform_GL, &pWindow->mConfig.mOptions);
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_setErrorFunction(FcWindowGL_X11_t* pWindow,
                                                                        int (*pFunction)(size_t error, void* data),
                                                                        void* data) {
    return FcWindowGL_DrawQueue_setErrorFunction(&pWindow->mDrawQueue, pFunction, data);
}

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_sync(FcWindowGL_X11_t* pWindow){
	FcWindow_Error_t mError;
	mError = FcWindowGL_DrawQueue_sync(&pWindow->mDrawQueue);

	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_push(FcWindowGL_X11_t* pWindow,
	void*(pFunction)(FcWindowGL_X11_t*, void*),
	void* data) {
	FcWindow_Error_t mError;
	FcAlgo_ProducerConsumer_Data_t mData;
	mData.id = e_FcAlgo_callFunction_fpp;
	mData.s0.p_vv = (FcWindow_Error_t (*)(void*, void*))(pFunction);
	mData.s1.v = pWindow;
	mData.s2.v = data;
	mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);

	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_pushCallback(FcWindowGL_X11_t* pWindow,
	void*(pFunction)(FcWindowGL_X11_t*, void*),
	void* data) {
	FcWindow_Error_t mError;
	FcAlgo_ProducerConsumer_Data_t mData;
	mData.id = e_FcAlgo_callbackFunction_fpp;
	mData.s0.p_vv = (FcWindow_Error_t (*)(void*, void*))pFunction;
	mData.s1.v = pWindow;
	mData.s2.v = data;
	mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_Callback_free(FcWindowGL_X11_t *pWindow){
	return FcWindowGL_DrawQueue_Callback_free(&pWindow->mDrawQueue);
}

FCDEF void FcWindowGL_X11_setDraw(FcWindowGL_X11_t* pWindow,
	void*(*callbackDrawWindow)(FcWindowGL_X11_t* pWindow, void* data0, void* data1, void* data2),
	 void* data0, void* data1, void* data2) {

	pWindow->mDraw = callbackDrawWindow;
	pWindow->mDrawData[0] = data0;
	pWindow->mDrawData[1] = data1;
	pWindow->mDrawData[2] = data2;
}

FCDEF void FcWindowGL_X11_setCallbackResizeWindow(
	FcWindowGL_X11_t* pWindow,
	void (*callbackResizeWindow)(unsigned int width,
		unsigned int height,
		void* data_0, void* data_1),
	void* data_0,
	void* data_1) {
	pWindow->mCallbackResizeWindow = callbackResizeWindow;
	pWindow->mDataResizeCallback[0] = data_0;
	pWindow->mDataResizeCallback[1] = data_1;
}

FCDEF void FcWindowGL_X11_setCallbackKeyboard(
	FcWindowGL_X11_t* pWindow,
	void (*callbackKeyboard)(unsigned int keyCode, unsigned int keyEvent,
		void* data_1,
		void* data_2),
	void* data_0, void* data_1) {
	pWindow->mCallbackKeyboard = callbackKeyboard;
	pWindow->mDataKeyboardCallback[0] = data_0;
	pWindow->mDataKeyboardCallback[1] = data_1;
}

FCDEF void FcWindowGL_X11_setCallbackMouse(
	FcWindowGL_X11_t* pWindow,
	void (*callbackMouse)(unsigned int x, unsigned int y,
		unsigned int touchKeyCode,
		void* data_0),
	void* data_0) {
	pWindow->mCallbackMouse = callbackMouse;
	pWindow->mDataMouseCallback = data_0;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_fullscreen(FcWindowGL_X11_t* pWindow) {
	FcPlatform_X11_t* pPlatform_X11;
	Display* mDisplay;
	FcWindow_Error_t mError;
	Atom mAtoms[2];
	if (!pWindow ||
		!pWindow->mPlatform_X11) {
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_fullscreen_pWindow_NULL;
			goto gError;
		}
		if (!pWindow->mPlatform_X11)
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_fullscreen_pWindow_mPlatform_X11_NULL;
		goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
	pPlatform_X11 = pWindow->mPlatform_X11;
	mDisplay = pPlatform_X11->mDisplay;
	mAtoms[0] = FC_X11_ATOM__NET_WM_STATE_FULLSCREEN(pPlatform_X11);
	mAtoms[1] = 0;
	XChangeProperty(mDisplay, pWindow->mWindow, FC_X11_ATOM__NET_WM_STATE(pPlatform_X11), XA_ATOM, 32, PropModeReplace, (unsigned char*)mAtoms, 1);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_show(FcWindowGL_X11_t* pWindow) {
	FcPlatform_X11_t* pPlatform_X11;
	FcWindow_Error_t mError;
	if (!pWindow ||
		!pWindow->mPlatform_X11) {
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_show_pWindow_NULL;
			goto gError;
		}
		if (!pWindow->mPlatform_X11)
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_show_pWindow_mPlatform_X11_NULL;

		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	mError = FCWINDOW_ERROR_NOERROR;
	if (False == XMapWindow(pPlatform_X11->mDisplay, pWindow->mWindow)) {
		mError = FCWINDOW_ERROR_XLIB;
		goto gError;
	}
gError:
	return mError;
}

FCDEF size_t FcWindowGL_X11_getHeight(FcWindowGL_X11_t* pWindow) {
	if (!pWindow)
		return 0;
	return pWindow->mHeight;
}

FCDEF size_t FcWindowGL_X11_getWidth(FcWindowGL_X11_t* pWindow) {
	if (!pWindow)
		return 0;
	return pWindow->mWidth;
}

FCDEF size_t FcWindowGL_X11_getWindowDPI(FcWindowGL_X11_t* pWindow){
	char* resourceString;
	char* type;
	XrmValue value;
	XrmDatabase 	db;
	if (!pWindow)
		return 0;
	resourceString = XResourceManagerString(pWindow->mPlatform_X11->mDisplay);
    if (resourceString == NULL)
        return 0;

    db = XrmGetStringDatabase(resourceString);

    if (XrmGetResource(db, "Xft.dpi", "String", &type, &value) == True) {
        if (value.addr != NULL) {
    		XrmDestroyDatabase(db);
            return atoi(value.addr);
        }
    }
gError:
    XrmDestroyDatabase(db);
	return 0;
}


FCDEF size_t FcWindowGL_X11_getClientHeight(FcWindowGL_X11_t* pWindow){
	FcPlatform_X11_t* pPlatform_X11;
	XWindowAttributes mXAttrib;
	if (!pWindow)
		return 0;
	pPlatform_X11 = pWindow->mPlatform_X11;
	if (XGetWindowAttributes(pWindow->mPlatform_X11->mDisplay, pWindow->mWindow, &mXAttrib)){
		return mXAttrib.height;
	}
}

FCDEF size_t FcWindowGL_X11_getClientWidth(FcWindowGL_X11_t* pWindow){
	FcPlatform_X11_t* pPlatform_X11;
	XWindowAttributes mXAttrib;
	if (!pWindow)
		return 0;
	pPlatform_X11 = pWindow->mPlatform_X11;
	if (XGetWindowAttributes(pWindow->mPlatform_X11->mDisplay, pWindow->mWindow, &mXAttrib)){
		return mXAttrib.width;
	}
}

FCDEF FcWindow_Error_t  FcWindowGL_X11_setTitle(FcWindowGL_X11_t* pWindow, const char* pText)
{
	FcWindow_Error_t mError;
	FcPlatform_X11_t* pPlatform_X11;
	XTextProperty tp;
	Display* mDisplay;
	Window mWindow;
	if (!pWindow ||
		!pWindow->mPlatform_X11 ||
		!pText) {
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_setTitle_pWindow_NULL;
			goto gError;
		}
		if (!pText) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_setTitle_pText_NULL;
		}
		if (!pWindow->mPlatform_X11) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_setTitle_pWindow_mPlatform_X11_NULL;
		}
		goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
	pPlatform_X11 = pWindow->mPlatform_X11;
	mDisplay = pWindow->mPlatform_X11->mDisplay;
	mWindow = pWindow->mWindow;
	Xutf8TextListToTextProperty(mDisplay, (char**)&pText, 1, XUTF8StringStyle, &tp);
	XSetWMName(mDisplay, mWindow, &tp);
	XFree(tp.value);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_setTimer1(FcWindowGL_X11_t* pWindow, size_t mTime, PFNFCWINDOWGLCALLBACKPROC pFunc, void* pData){
	FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
	pWindow->mTime1Function = pFunc;
	pWindow->mTime1Msc = mTime;
	pWindow->mTime1Data = pData;
	return mError;
}

/*FCDEF FcWindow_Error_t FcWindowGL_X11_wait_fd(int fd, double msc){
    struct timeval mTimeValue;
    fd_set mFDSet;
    FD_ZERO(&mFDSet);
    FD_SET(fd, &mFDSet);
    mTimeValue.tv_sec = trunc(msc);
    mTimeValue.tv_usec = (msc - trunc(msc))*1000;
    return select(fd+1, &mFDSet, 0, 0, &mTimeValue);
}*/

FCDEF FcWindow_Error_t FcWindowGL_X11_dispatch(FcWindowGL_X11_t* pWindow) {
	size_t              i, j, x, y;
	bool                exit;
	XEvent              event;
	FcPlatform_X11_t* pPlatform_X11;
	Display* mDisplay;
	FcWindow_Error_t           mError = FCWINDOW_ERROR_NOERROR;
	if (NULL == pWindow ||
		NULL == pWindow->mPlatform_X11) {
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_dispatch_pWindow_NULL;
			goto gError;
		}
		if (!pWindow->mPlatform_X11) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_dispatch_pWindow__mPlatform_X11_NULL;
		}
		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	mDisplay = pWindow->mPlatform_X11->mDisplay;

	mError = FcWindowGL_X11_show(pWindow);
	if (mError)
		goto gError;

	exit = false;
	while (!exit) {
		XNextEvent(mDisplay, &event);
		switch (event.type) {
		case ClientMessage:
			if (event.xclient.message_type == FC_X11_ATOM_WM_PROTOCOLS(pPlatform_X11)) {
				const Atom protocol = event.xclient.data.l[0];
				if (protocol == FC_X11_ATOM_WM_DELETE_WINDOW(pPlatform_X11))
					exit = true;
				else if (protocol == FC_X11_ATOM_WM_GL_ERROR(pPlatform_X11)) {
					mError = (FcWindow_Error_t)event.xclient.data.l[1];
					exit = true;
				}
			}
			break;
		case KeyPress:
			i = event.xkey.state;
			j = event.xkey.keycode & 0xff;
			x = pWindow->mKeyCode[j][0];
			y = pWindow->mKeyCode[j][1];

			i &= (ShiftMask | //Shift
				LockMask | //Caps Lock
				ControlMask | //Ctrl
				Mod1Mask | //Alt
				Mod2Mask | //Num_Lock
				Mod3Mask | //Scroll_Lock
				Mod4Mask | //Windows
				Mod5Mask);

			//(i & ShiftMask) ||
			//((i & LockMask) && (dpy->lock_meaning == XK_Shift_Lock)

			if (IsKeypadKey(x)) {
				if (i & Mod2Mask)
					i = y;
				else
					i = x;
			}
			else if (i & LockMask) {
				if (i & ShiftMask) {
					i = x;
				}
				else {
					i = y;
				}
			}
			else {
				i = x;
			}

			//printf("    %s\n", XKeysymToString(i));

			//if (XK_ISO_Next_Group == XLookupKeysym(&event.xkey, 1)){
			//    printf("xk_iso_next_group key pressed\n");
			//}
			//IsKeypadKey();
			//IsPrivateKeypadKey();
			//IsCursorKey();
			//IsPFKey();
			//IsFunctionKey();
			//IsMiscFunctionKey();
			//for (j = 0; j < 0xffff; j++) {
			//	i = FcWindowGL_X11_KeysymToUnicode(j);
			//	printf("%zu\n", i);
			//}
			i = FcWindowGL_X11_KeysymToUnicode(i);

			pWindow->mCallbackKeyboard(i, FCWINDOW_KEYBOARD_PRESS,	pWindow->mDataKeyboardCallback[0],	pWindow->mDataKeyboardCallback[1]);
			break;
		case KeyRelease:
            //event.xkey.type;
			pWindow->mCallbackKeyboard(event.xkey.keycode, FCWINDOW_KEYBOARD_RELEASE, pWindow->mDataKeyboardCallback[0], pWindow->mDataKeyboardCallback[1]);
			break;
		case KeymapNotify:
			//for (i = 0; i < 32; i++)
			//	printf("%d\t", event.xkeymap.key_vector[i]);
			//printf("\n");
			break;
		case MappingNotify:
			XRefreshKeyboardMapping(&event.xmapping);
			break;
		case ButtonPress:
			switch (event.xbutton.button) {
				case Button1: i = FCWINDOW_MOUSE_Left_PRESS; break;
				case Button2: i = FCWINDOW_MOUSE_Middle_PRESS; break;
				case Button3: i = FCWINDOW_MOUSE_Right_PRESS; break;
				case Button4: i = FCWINDOW_MOUSE_X_BUTTON_PRESS; break;
			default: i = FCWINDOW_MOUSE_UNKNOWN; break;
			}
			pWindow->mCallbackMouse(event.xmotion.x, pWindow->mHeight - event.xmotion.y,
				i, pWindow->mDataMouseCallback);
			break;
		case ButtonRelease:
			switch (event.xbutton.button) {
				case Button1: i = FCWINDOW_MOUSE_Left_RELEASE; break;
				case Button2: i = FCWINDOW_MOUSE_Middle_RELEASE; break;
				case Button3: i = FCWINDOW_MOUSE_Right_RELEASE; break;
				case Button4: i = FCWINDOW_MOUSE_X_BUTTON_RELEASE; break;
			default: i = FCWINDOW_MOUSE_UNKNOWN; break;
			}
			pWindow->mCallbackMouse(event.xmotion.x, pWindow->mHeight - event.xmotion.y,
				i, pWindow->mDataMouseCallback);
			break;
		case MotionNotify:
			pWindow->mMouseX = event.xmotion.x;
			pWindow->mMouseY = pWindow->mHeight - event.xmotion.y;
			pWindow->mCallbackMouse(event.xmotion.x, pWindow->mHeight - event.xmotion.y,
				FCWINDOW_MOUSE_Motion, pWindow->mDataMouseCallback);
			break;
		case EnterNotify:
			//printf("EnterNotify\n");
			break;
		case LeaveNotify:
			break;
		case FocusIn:
			//printf("FocusIn\n");
			break;
		case FocusOut:
			break;
		case Expose:

			if (event.xexpose.count)
				continue;
			//pWindow->mWidth = event.xexpose.width;
			//pWindow->mHeight = event.xexpose.height;
			//pWindow->mCallbackResizeWindow(pWindow->mWidth, pWindow->mHeight,
			//                               pWindow->mDataResizeCallback[0],
			//                               pWindow->mDataResizeCallback[1]);

			//int error = XClearWindow(mDisplay, pWindow->mWindow);
			break;
		case GraphicsExpose:
			break;
		case NoExpose:
			break;
		case VisibilityNotify:
			break;
		case CreateNotify:

			//////////////////

			break;
		case DestroyNotify:
			exit = 1;
			break;
		case UnmapNotify:
			break;
		case MapNotify:
			break;
		case MapRequest:
			break;
		case ReparentNotify:
			break;
		case ConfigureNotify:
			pWindow->mWidth = event.xconfigure.width;
			pWindow->mHeight = event.xconfigure.height;
			pWindow->mCallbackResizeWindow(pWindow->mWidth, pWindow->mHeight,
				pWindow->mDataResizeCallback[0],
				pWindow->mDataResizeCallback[1]);
			FcWindowGL_resize_X11(pWindow->mWidth, pWindow->mHeight, pWindow, 0);
			break;
		case ConfigureRequest:
			break;
		case GravityNotify:
			break;
		case ResizeRequest:
			break;
		case CirculateNotify:
			break;
		case CirculateRequest:
			break;
		case PropertyNotify:
			event.xproperty.atom;
			event.xproperty.state;
			if (event.xproperty.atom == FC_X11_ATOM_XKLAVIER_STATE(pPlatform_X11)) {
				if (event.xproperty.state == PropertyNewValue) {
					Atom mType;
					int mFormat, * mProp;
					unsigned long mNumItems, mAfterReturn;

					if (Success == XGetWindowProperty(mDisplay, pWindow->mWindow, event.xproperty.atom,
						0, (~0L), False,
						AnyPropertyType,
						&mType,
						&mFormat,
						&mNumItems,
						&mAfterReturn,
						(unsigned char**)&mProp)) {
						//printf("%s\n", XGetAtomName(mDisplay, mType));

						if (mNumItems && mType == XA_INTEGER)
							mError = FcWindowGL_X11_initKeyboard(pWindow, mProp[0]);
						XFree(mProp);
					}

					if (mError)
						goto gError;
				} //else if (event.xproperty.state == PropertyDelete);
			}
			else if (event.xproperty.atom == FC_X11_ATOM__NET_WM_STATE(pPlatform_X11)) {
				FC_X11_ATOM__NET_WM_STATE_MODAL(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_STICKY(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_MAXIMIZED_VERT(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_MAXIMIZED_HORZ(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_SHADED(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_SKIP_TASKBAR(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_SKIP_PAGER(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_HIDDEN(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_FULLSCREEN(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_ABOVE(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_BELOW(pPlatform_X11);
				FC_X11_ATOM__NET_WM_STATE_DEMANDS_ATTENTION(pPlatform_X11);
				//FC_X11_ATOM__NET_WM_STATE_FOCUSED(pPlatform_X11);
			}

			//FcWindowGL_X11_printPropertyName(
			//	pPlatform_X11, mDisplay, pWindow->mWindow, event.xproperty.atom
			//);
			break;
		case SelectionClear:
			break;
		case SelectionRequest:
			break;
		case SelectionNotify:
			break;
		case ColormapNotify:
			break;
		case GenericEvent:
			break;
		}
	}

gError:
	if (mError) {
		FcWindowGL_X11_free(pWindow);
	}
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_initKeyboard(FcWindowGL_X11_t* pWindow, unsigned offsetCode) {
	FcWindow_Error_t           mError;
	KeySym* mKeySyms;
	KeySym* mSyms;
	Display* mDisplay;
	FcPlatform_X11_t* pPlatform_X11;
	static int k = 0;
	printf("%d\n", k++);
	int mMinCode, mMaxCode, mCodeWidth;
	unsigned i, j;
	if (!pWindow ||
		!pWindow->mPlatform_X11 ||
		!pWindow->mPlatform_X11->mDisplay) {
		FcWindow_Error("FcPlatform_X11_initKeyboard: Incorrect parameter transmission!", NULL);
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_initKeyboard_pWindow_NULL;
		}
		else if (pWindow->mPlatform_X11) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_initKeyboard_pWindow_mPlatform_X11_NULL;
		}
		else {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_initKeyboard_pWindow_mPlatform_X11_mDisplay_NULL;
		}
		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	mDisplay = pPlatform_X11->mDisplay;
	mError = FCWINDOW_ERROR_NOERROR;
	XDisplayKeycodes(mDisplay, &mMinCode, &mMaxCode);
	mKeySyms = XGetKeyboardMapping(mDisplay, mMinCode, mMaxCode - mMinCode + 1, &mCodeWidth);
	if (!mKeySyms) {
		FcWindow_Error("%s\n", "Unable to get keyboard mapping table!");
		goto gError;
	}
	mMaxCode = mMaxCode > 255 ? 255 : mMaxCode;
	offsetCode *= 2;
	for (i = mMinCode; i <= mMaxCode; i++)
	{
		mSyms = mKeySyms + (i - mMinCode) * mCodeWidth;

		if (mCodeWidth > 0 + offsetCode)
			pWindow->mKeyCode[i][0] = mSyms[0 + offsetCode];
		if (mCodeWidth > 1 + offsetCode)
			pWindow->mKeyCode[i][1] = mSyms[1 + offsetCode];

		for (j = 0; j < mCodeWidth; j++) {
			char* pCode = XKeysymToString(mSyms[j]);
			if (pCode != NoSymbol)
				printf("%16s\t", pCode);
		}
		printf("\n");
	}
	XFree(mKeySyms);
gError:
	return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_X11_free(FcWindowGL_X11_t* pWindow) {
	FcPlatform_X11_t* pPlatform_X11;
	Display* mDisplay;
	FcAlgo_ProducerConsumer_Data_t mData;
	FcWindow_Error_t mError;
	if (NULL == pWindow ||
		NULL == pWindow->mPlatform_X11) {
		if (!pWindow) {
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_free_pWindow_NULL;
			goto gError;
		}
		if (!pWindow->mPlatform_X11)
			mError = FCWINDOW_ERROR_X11_FcWindowGL_X11_free_pWindow_mPlatform_X11_NULL;
		goto gError;
	}
	pPlatform_X11 = pWindow->mPlatform_X11;
	mDisplay = pWindow->mPlatform_X11->mDisplay;

	mData.id = e_FcAlgo_callFunction_fp;
	mData.s0.p_v = (FcWindow_Error_t (*)(void*))FcWindowGL_X11_DrawQueue_free;
	mData.s1.v = pWindow;
	mData.s2.v = NULL;
	mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
	if (mError) {
		goto gError;
	}
	mError = FcWindowGL_DrawQueue_free(&pWindow->mDrawQueue);

	FcGLX_Window_Options_free(pWindow->mPlatform_GL, &pWindow->mConfig.mOptions);
	//mError = FcAlgo_ProducerConsumer_freeLock(&pWindow->mDrawQueue);

	if (mDisplay && pWindow->mWindow) {
		XUnmapWindow(mDisplay, pWindow->mWindow);
		XDestroyWindow(mDisplay, pWindow->mWindow);
		if (pWindow->mColormap)
			XFreeColormap(mDisplay, pWindow->mColormap);
	}
	memset(pWindow, 0, sizeof(*pWindow));
gError:
	return mError;
}

#endif //WINDOWS_X11_FCWINDOWGL_X11_DEFINITION_H
#endif //linux