


#include <stdint.h>

typedef size_t FcError_t;

#define GLSL(str) (const char*)"#version 320 es\n" #str

#define FCDEF static inline

#ifdef _WIN32
#define _FCWINDOWGL_ATOM_WM_GL_ERROR					(WM_USER + 1)
#define _FCWINDOWGL_MOUSE_SCROLLUP						(WM_USER + 2)
#define _FCWINDOWGL_MOUSE_SCROLLDOWN					(WM_USER + 3)	
#define _FCWINDOW_MOUSE_Forward_RELEASE					(WM_USER + 4)
#define _FCWINDOW_MOUSE_Forward_PRESS					(WM_USER + 5)
#define _FCWINDOW_MOUSE_Forward_Double_PRESS			(WM_USER + 6)
#define _FCWINDOW_MOUSE_Back_RELEASE					(WM_USER + 7)
#define _FCWINDOW_MOUSE_Back_PRESS						(WM_USER + 8)
#define _FCWINDOW_MOUSE_Back_Double_PRESS				(WM_USER + 9)

#define _FCWINDOW_TOUCH_TAP_PRESS						(WM_USER + 10)	
#define _FCWINDOW_TOUCH_TAP_RELEASE						(WM_USER + 11)	
#define _FCWINDOW_TOUCH_TAP_MOVE						(WM_USER + 12)	
#define _FCWINDOW_TOUCH_TAPS_PRESS						(WM_USER + 13)	
#define _FCWINDOW_TOUCH_TAPS_ONE_RELEASE				(WM_USER + 14)	

#define FCAUDIO_STOP_0									(WM_USER + 15)
#define FCAUDIO_STOP_1									(WM_USER + 16)
#define FCAUDIO_STOP_2									(WM_USER + 17)
#define FCAUDIO_STOP_3									(WM_USER + 18)
#define FCAUDIO_START_0									(WM_USER + 19)
#define FCAUDIO_START_1									(WM_USER + 20)
#define FCAUDIO_START_2									(WM_USER + 21)
#define FCAUDIO_START_3									(WM_USER + 22)
#define FCAUDIO_ADD_0									(WM_USER + 23)
#define FCAUDIO_ADD_1									(WM_USER + 24)
#define FCAUDIO_ADD_2 									(WM_USER + 25)
#define FCAUDIO_ADD_3									(WM_USER + 26)
#define FCAUDIO_ADD_0_REPEAT							(WM_USER + 27)
#define FCAUDIO_ADD_1_REPEAT							(WM_USER + 28)
#define FCAUDIO_ADD_2_REPEAT							(WM_USER + 29)
#define FCAUDIO_ADD_3_REPEAT							(WM_USER + 30)
#endif

#define FCLIBSSAFECALL(Error, Function, Error_Code) if (!Function){	Error = Error_Code;	goto gError; }
#define FCLIBSSAFECALLF(Error, Function) Error = Function; if (Error){	goto gError;}
#define FCLIBSSAFECALLOK(Error, Function, Error_Code) if (Function){	Error = Error_Code;	goto gError; }
#define FCLIBSSAFECALLFNULLERROR(mResult, Function) if ((mResult = Function) == NULL) { goto gError; }