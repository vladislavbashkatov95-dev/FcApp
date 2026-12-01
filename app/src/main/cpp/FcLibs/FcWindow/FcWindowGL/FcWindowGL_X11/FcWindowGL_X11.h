#if defined(__gnu_linux__)
#ifndef WINDOWS_X11_FCWINDOWGL_X11_H
#define WINDOWS_X11_FCWINDOWGL_X11_H

#include "../FcWindow/FcWindow_config.h"
#include "include/FcWindowGL_X11_Atoms.h"
#include "../FcWindowGL/FcWindowGL_DrawQueue.h"


typedef struct FcWindowGL_X11_t FcWindowGL_X11_t;

typedef void (APIENTRYP PFNFCWINDOWGLCALLBACKPROC)(FcWindowGL_X11_t* pWindow, void* data_0, void* data_1, void* data_2);

struct FcWindowGL_X11_t {
	FcPlatform_X11_t* 				mPlatform_X11;
	FcPlatform_GL_t* 				mPlatform_GL;
	FcWindowGL_DrawQueue_t 			mDrawQueue;
	FcGL_Context_Window_Options_t 	mConfig;
	FcGL_Context_Window_t 			mContext;
	Window 							mWindow;
	Colormap 						mColormap;

	PFNFCWINDOWGLCALLBACKPROC		mTime1Function;
	size_t 							mTime1Msc;
	void* 							mTime1Data;

	size_t                          mWidthHeightThread;
	size_t                          mHeight;
	size_t                          mWidth;
	ptrdiff_t                       mMouseX;
	ptrdiff_t                       mMouseY;

	KeySym                          mKeyCode[256][2];

	void (*mCallbackKeyboard)(unsigned int keyCode, unsigned int keyEvent, void* data_0, void* data_1);
	void (*mCallbackMouse)(unsigned int x, unsigned int y, unsigned int touchKeyCode, void* data_0);
	void (*mCallbackResizeWindow)(unsigned int width, unsigned int height, void* data_0, void* data_1);
	void* (*mDraw)(FcWindowGL_X11_t* pWindow, void* pData0, void* pData1, void* pData2);
	void* mDataMouseCallback;
	void* mDataKeyboardCallback[2];
	void* mDataResizeCallback[2];
	void* mDrawData[3];
	float mFieldColor[4];
};

enum FCWINDOW_KEYBOARD_EVENT {
	FCWINDOW_KEYBOARD_Backspace = XK_BackSpace,
	FCWINDOW_KEYBOARD_Tab = XK_Tab,
	FCWINDOW_KEYBOARD_Linefeed = XK_Linefeed,
	FCWINDOW_KEYBOARD_Clear = XK_Clear,
	FCWINDOW_KEYBOARD_Return = XK_Return,
	FCWINDOW_KEYBOARD_Pause = XK_Pause,
	FCWINDOW_KEYBOARD_Scroll_Lock = XK_Scroll_Lock,
	FCWINDOW_KEYBOARD_Sys_Req = XK_Sys_Req,
	FCWINDOW_KEYBOARD_Escape = XK_Escape,
	FCWINDOW_KEYBOARD_Delete = XK_Delete,

	FCWINDOW_KEYBOARD_Home = XK_Home,
	FCWINDOW_KEYBOARD_Left = XK_Left,
	FCWINDOW_KEYBOARD_Up = XK_Up,
	FCWINDOW_KEYBOARD_Right = XK_Right,
	FCWINDOW_KEYBOARD_Down = XK_Down,
	FCWINDOW_KEYBOARD_Prior = XK_Prior,
	FCWINDOW_KEYBOARD_Page_Up = XK_Page_Up,
	FCWINDOW_KEYBOARD_Next = XK_Next,
	FCWINDOW_KEYBOARD_Page_Down = XK_Page_Down,
	FCWINDOW_KEYBOARD_End = XK_End,
	FCWINDOW_KEYBOARD_Begin = XK_Begin,

	FCWINDOW_KEYBOARD_Select = XK_Select,
	FCWINDOW_KEYBOARD_Print = XK_Print,
	FCWINDOW_KEYBOARD_Execute = XK_Execute,
	FCWINDOW_KEYBOARD_Insert = XK_Insert,
	FCWINDOW_KEYBOARD_Undo = XK_Undo,
	FCWINDOW_KEYBOARD_Redo = XK_Redo,
	FCWINDOW_KEYBOARD_Menu = XK_Menu,
	FCWINDOW_KEYBOARD_Find = XK_Find,
	FCWINDOW_KEYBOARD_Cancel = XK_Cancel,
	FCWINDOW_KEYBOARD_Help = XK_Help,
	FCWINDOW_KEYBOARD_Break = XK_Break,
	FCWINDOW_KEYBOARD_Mode_Switch = XK_Mode_switch,   /* Character set switch */
	FCWINDOW_KEYBOARD_Script_Switch = XK_script_switch, /* Alias for mode_switch */
	FCWINDOW_KEYBOARD_Num_Lock = XK_Num_Lock,

	FCWINDOW_KEYBOARD_Shift_L = XK_Shift_L,
	FCWINDOW_KEYBOARD_Shift_R = XK_Shift_R,
	FCWINDOW_KEYBOARD_Control_L = XK_Control_L,
	FCWINDOW_KEYBOARD_Control_R = XK_Control_R,
	FCWINDOW_KEYBOARD_Caps_Lock = XK_Caps_Lock,
	FCWINDOW_KEYBOARD_Shift_Lock = XK_Shift_Lock,

	FCWINDOW_KEYBOARD_Meta_L = XK_Meta_L, 	/* Left Meta */
	FCWINDOW_KEYBOARD_Meta_R = XK_Meta_R, 	/* Right Meta */
	FCWINDOW_KEYBOARD_Alt_L = XK_Alt_L, 	/* Left Alt */
	FCWINDOW_KEYBOARD_Alt_R = XK_Alt_R, 	/* Right Alt */
	FCWINDOW_KEYBOARD_Super_L = XK_Super_L, 	/* Left Super */
	FCWINDOW_KEYBOARD_Super_R = XK_Super_R, 	/* Right Super */
	FCWINDOW_KEYBOARD_Hyper_L = XK_Hyper_L, 	/* Left Hyper */
	FCWINDOW_KEYBOARD_Hyper_R = XK_Hyper_R, 	/* Right Hyper */

	FCWINDOW_KEYBOARD_Mode_switch = XK_Mode_switch,  /*  	Mode switch, script switch, character set switch */
	FCWINDOW_KEYBOARD_script_switch = XK_script_switch,  /*  	Alias for mode switch, script switch, character set switch */
	FCWINDOW_KEYBOARD_KP_Space = XK_KP_Space,  /*  	Keypad Space */
	FCWINDOW_KEYBOARD_KP_Tab = XK_KP_Tab,  /*  	Keypad Tab */
	FCWINDOW_KEYBOARD_KP_Enter = XK_KP_Enter,  /*  	Keypad Enter */
	FCWINDOW_KEYBOARD_KP_F1 = XK_KP_F1,  /*  	Keypad F1, PF1, a */
	FCWINDOW_KEYBOARD_KP_F2 = XK_KP_F2,  /*  	Keypad F2, PF2, b */
	FCWINDOW_KEYBOARD_KP_F3 = XK_KP_F3,  /*  	Keypad F3, PF3, c */
	FCWINDOW_KEYBOARD_KP_F4 = XK_KP_F4,  /*  	Keypad F4, PF4, d */
	FCWINDOW_KEYBOARD_KP_Equal = XK_KP_Equal,  /*  	Keypad equals sign */
	FCWINDOW_KEYBOARD_KP_Multiply = XK_KP_Multiply, /*  Keypad multiplication sign, asterisk */
	FCWINDOW_KEYBOARD_KP_Add = XK_KP_Add,  /*  	Keypad plus sign */
	FCWINDOW_KEYBOARD_KP_Separator = XK_KP_Separator,  /*  	Keypad separator, comma */
	FCWINDOW_KEYBOARD_KP_Subtract = XK_KP_Subtract,  /*  	Keypad minus sign, hyphen */
	FCWINDOW_KEYBOARD_KP_Decimal = XK_KP_Decimal,  /*  	Keypad decimal point, full stop */
	FCWINDOW_KEYBOARD_KP_Divide = XK_KP_Divide,  /*  	Keypad division sign, solidus */
	FCWINDOW_KEYBOARD_KP_0 = XK_KP_0,  /*  	Keypad digit zero */
	FCWINDOW_KEYBOARD_KP_1 = XK_KP_1,  /*  	Keypad digit one */
	FCWINDOW_KEYBOARD_KP_2 = XK_KP_2,  /*  	Keypad digit two */
	FCWINDOW_KEYBOARD_KP_3 = XK_KP_3,  /*  	Keypad digit three */
	FCWINDOW_KEYBOARD_KP_4 = XK_KP_4,  /*  	Keypad digit four */
	FCWINDOW_KEYBOARD_KP_5 = XK_KP_5,  /*  	Keypad digit five */
	FCWINDOW_KEYBOARD_KP_6 = XK_KP_6,  /*  	Keypad digit six */
	FCWINDOW_KEYBOARD_KP_7 = XK_KP_7,  /*  	Keypad digit seven */
	FCWINDOW_KEYBOARD_KP_8 = XK_KP_8,  /*  	Keypad digit eight */
	FCWINDOW_KEYBOARD_KP_9 = XK_KP_9,  /*  	Keypad digit nine */
	FCWINDOW_KEYBOARD_F1 = XK_F1,  /*  	F1 mFunction key */
	FCWINDOW_KEYBOARD_F2 = XK_F2,  /*  	F2 mFunction key */
	FCWINDOW_KEYBOARD_F3 = XK_F3,  /*  	F3 mFunction key */
	FCWINDOW_KEYBOARD_F4 = XK_F4,  /*  	F4 mFunction key */
	FCWINDOW_KEYBOARD_F5 = XK_F5,  /*  	F5 mFunction key */
	FCWINDOW_KEYBOARD_F6 = XK_F6,  /*  	F6 mFunction key */
	FCWINDOW_KEYBOARD_F7 = XK_F7,  /*  	F7 mFunction key */
	FCWINDOW_KEYBOARD_F8 = XK_F8,  /*  	F8 mFunction key */
	FCWINDOW_KEYBOARD_F9 = XK_F9,  /*  	F9 mFunction key */
	FCWINDOW_KEYBOARD_F10 = XK_F10,  /*  	F10 mFunction key */
	FCWINDOW_KEYBOARD_F11 = XK_F11,  /*  	F11 mFunction key */
	FCWINDOW_KEYBOARD_L1 = XK_L1,  /*  	L1 mFunction key */
	FCWINDOW_KEYBOARD_F12 = XK_F12,  /*  	F12 mFunction key */
	FCWINDOW_KEYBOARD_L2 = XK_L2,  /*  	L2 mFunction key */
	FCWINDOW_KEYBOARD_F13 = XK_F13,  /*  	F13 mFunction key */
	FCWINDOW_KEYBOARD_L3 = XK_L3,  /*  	L3 mFunction key */
	FCWINDOW_KEYBOARD_F14 = XK_F14,  /*  	F14 mFunction key */
	FCWINDOW_KEYBOARD_L4 = XK_L4,  /*  	L4 mFunction key */
	FCWINDOW_KEYBOARD_F15 = XK_F15,  /*  	F15 mFunction key */
	FCWINDOW_KEYBOARD_L5 = XK_L5,  /*  	L5 mFunction key */
	FCWINDOW_KEYBOARD_F16 = XK_F16,  /*  	F16 mFunction key */
	FCWINDOW_KEYBOARD_L6 = XK_L6,  /*  	L6 mFunction key */
	FCWINDOW_KEYBOARD_F17 = XK_F17,  /*  	F17 mFunction key */
	FCWINDOW_KEYBOARD_L7 = XK_L7,  /*  	L7 mFunction key */
	FCWINDOW_KEYBOARD_F18 = XK_F18,  /*  	F18 mFunction key */
	FCWINDOW_KEYBOARD_L8 = XK_L8,  /*  	L8 mFunction key */
	FCWINDOW_KEYBOARD_F19 = XK_F19,  /*  	F19 mFunction key */
	FCWINDOW_KEYBOARD_L9 = XK_L9,  /*  	L9 mFunction key */
	FCWINDOW_KEYBOARD_F20 = XK_F20,  /*  	F20 mFunction key */
	FCWINDOW_KEYBOARD_L10 = XK_L10,  /*  	L10 mFunction key */
	FCWINDOW_KEYBOARD_F21 = XK_F21,  /*  	F21 mFunction key */
	FCWINDOW_KEYBOARD_R1 = XK_R1,  /*  	R1 mFunction key */
	FCWINDOW_KEYBOARD_F22 = XK_F22,  /*  	F22 mFunction key */
	FCWINDOW_KEYBOARD_R2 = XK_R2,  /*  	R2 mFunction key */
	FCWINDOW_KEYBOARD_F23 = XK_F23,  /*  	F23 mFunction key */
	FCWINDOW_KEYBOARD_R3 = XK_R3,  /*  	R3 mFunction key */
	FCWINDOW_KEYBOARD_F24 = XK_F24,  /*  	F24 mFunction key */
	FCWINDOW_KEYBOARD_R4 = XK_R4,  /*  	R4 mFunction key */
	FCWINDOW_KEYBOARD_F25 = XK_F25,  /*  	F25 mFunction key */
	FCWINDOW_KEYBOARD_R5 = XK_R5,  /*  	R5 mFunction key */
	FCWINDOW_KEYBOARD_F26 = XK_F26,  /*  	F26 mFunction key */
	FCWINDOW_KEYBOARD_R6 = XK_R6,  /*  	R6 mFunction key */
	FCWINDOW_KEYBOARD_F27 = XK_F27,  /*  	F27 mFunction key */
	FCWINDOW_KEYBOARD_R7 = XK_R7,  /*  	R7 mFunction key */
	FCWINDOW_KEYBOARD_F28 = XK_F28,  /*  	F28 mFunction key */
	FCWINDOW_KEYBOARD_R8 = XK_R8,  /*  	R8 mFunction key */
	FCWINDOW_KEYBOARD_F29 = XK_F29,  /*  	F29 mFunction key */
	FCWINDOW_KEYBOARD_R9 = XK_R9,  /*  	R9 mFunction key */
	FCWINDOW_KEYBOARD_F30 = XK_F30,  /*  	F30 mFunction key */
	FCWINDOW_KEYBOARD_R10 = XK_R10,  /*  	R10 mFunction key */
	FCWINDOW_KEYBOARD_F31 = XK_F31,  /*  	F31 mFunction key */
	FCWINDOW_KEYBOARD_R11 = XK_R11,  /*  	R11 mFunction key */
	FCWINDOW_KEYBOARD_F32 = XK_F32,  /*  	F32 mFunction key */
	FCWINDOW_KEYBOARD_R12 = XK_R12,  /*  	R12 mFunction key */
	FCWINDOW_KEYBOARD_R13 = XK_R13,  /*  	F33 mFunction key */
	FCWINDOW_KEYBOARD_F33 = XK_F33,  /*  	R13 mFunction key */
	FCWINDOW_KEYBOARD_F34 = XK_F34,  /*  	F34 mFunction key */
	FCWINDOW_KEYBOARD_R14 = XK_R14,  /*  	R14 mFunction key */
	FCWINDOW_KEYBOARD_F35 = XK_F35,  /*  	F35 mFunction key */
	FCWINDOW_KEYBOARD_R15 = XK_R15,  /*  	R15 mFunction key */
};

FCDEF FcWindow_Error_t FcWindowGL_X11(FcPlatform_X11_t* pPlatform_X11, FcPlatform_GL_t* pPlatform_GL, FcWindowGL_X11_t* pWindow, FcWindow_config_t* pConfig);
FCDEF FcWindow_Error_t FcWindowGL_X11_setTitle(FcWindowGL_X11_t* pWindow, const char* pText);
FCDEF FcWindow_Error_t FcWindowGL_X11_show(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_dispatch(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_free(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_fullscreen(FcWindowGL_X11_t* pWindow);
FCDEF void FcWindowGL_resize_X11(unsigned int width, unsigned int height, void* pWindow, void* data_0);
FCDEF FcPlatform_GL_t* FcWindowGL_X11_getPlatform_GL(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Adaptive(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Enable(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Disable(FcWindowGL_X11_t* pWindow);

FCDEF void FcWindowGL_X11_setDraw(FcWindowGL_X11_t* pWindow, void*(*callbackDrawWindow)(FcWindowGL_X11_t* pWindow, void* data0, void* data1, void* data2), void* data0, void* data1, void* data2);
FCDEF void FcWindowGL_X11_setCallbackResizeWindow(FcWindowGL_X11_t* pWindow, void (*callbackResizeWindow)(unsigned int width, unsigned int height, void* data_0, void* data_1), void* data_0, void* data_1);
FCDEF void FcWindowGL_X11_setCallbackKeyboard(FcWindowGL_X11_t* pWindow, void (*callbackKeyboard)(unsigned int keyCode, unsigned int keyEvent, void* data_1, void* data_2), void* data_0, void* data_1);
FCDEF void FcWindowGL_X11_setCallbackMouse(FcWindowGL_X11_t* pWindow, void (*callbackMouse)(unsigned int x, unsigned int y,	unsigned int touchKeyCode, void* data_0), void* data_0);

FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_setErrorFunction(FcWindowGL_X11_t* pWindow, int (*pFunction)(size_t error, void* data), void* data);
FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_push(FcWindowGL_X11_t* pWindow,	void*(pFunction)(FcWindowGL_X11_t*, void*), void* data);
FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_pushCallback(FcWindowGL_X11_t* pWindow, void*(pFunction)(FcWindowGL_X11_t*, void*), void* data);
FCDEF FcWindow_Error_t FcWindowGL_X11_GraphicsQueue_Callback_free(FcWindowGL_X11_t *pWindow);

FCDEF size_t FcWindowGL_getMouse_Y_X11(FcWindowGL_X11_t* pWindow);
FCDEF size_t FcWindowGL_getMouse_X_X11(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Enable(FcWindowGL_X11_t* pWindow);
FCDEF FcWindow_Error_t FcWindowGL_X11_vSync_Disable(FcWindowGL_X11_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_X11_hideCursor(FcWindowGL_X11_t* pWindow);

FCDEF FcWindow_Error_t FcWindowGL_X11_setTimer1(FcWindowGL_X11_t* pWindow, size_t mTime, PFNFCWINDOWGLCALLBACKPROC pFunc, void* pData);

#endif //WINDOWS_X11_FCWINDOWGL_X11_H
#endif //linux
