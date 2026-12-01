#ifndef _FCUI_INPUT_H_
#define _FCUI_INPUT_H_

#include "FcUI_Error.h"
#include "FcUI_Setting.h"
#include "FcUI_Window.h"

enum {
    FCUI_INPUT_DEVICE_NONE,
    FCUI_INPUT_DEVICE_TOUCH,
    FCUI_INPUT_DEVICE_MOUSE,
    FCUI_INPUT_DEVICE_KEYBOARD,
    FCUI_INPUT_WINDOW_EVENT
};

typedef unsigned FcUI_Input_type_t;

typedef struct _FcUI_Device_Keyboard_t{
    unsigned int keyCode;
    unsigned int keyEvent;
}FcUI_Device_Keyboard_t;

typedef struct _FcUI_Device_Mouse_t{
    unsigned int x;
    unsigned int y;
    FCWINDOW_MOUSE_t mouseKeyCode;
}FcUI_Device_Mouse_t;

typedef struct _FcUI_Device_Touch_t{
    unsigned int x;
    unsigned int y;
    FCWINDOW_TOUCH_t touchKeyCode;
}FcUI_Device_Touch_t;

typedef struct _FcUI_Window_Event_t {
    size_t uMsg;
    size_t wParam;
    size_t lParam;
}FcUI_Window_Event_t;

typedef union _FcUI_DeviceEvent_t{
    FcUI_Device_Touch_t     mTouch;
    FcUI_Device_Mouse_t     mMouse;
    FcUI_Device_Keyboard_t  mKeyboard;
    FcUI_Window_Event_t     mEvent;
}FcUI_DeviceEvent_t;

typedef struct _FcUI_Input_data_t{
    FcUI_Input_type_t   mType;
    FcUI_DeviceEvent_t  mEvent;
} FcUI_Input_data_t;

typedef size_t (*PFNFCUIINPUTFUNCTIONPROC)(FcUI_Input_data_t* pInput, void* pUI);

typedef struct _FcUI_Input_t{
    PFNFCUIINPUTFUNCTIONPROC mFunction;
    void* mData;
}FcUI_Input_t;

FCUIDEF size_t FcUI_Input_emptyFunction(FcUI_Input_data_t* pInput, void* pUI) { return 0; }

FCUIDEF FcError_t FcUI_Input(FcUI_Input_t* pInput, PFNFCUIINPUTFUNCTIONPROC pFunction, void* pData) {
    FcError_t mError = FCERROR_NOERROR;
    FCUISAFECALL(mError, pInput, FCUI_ERROR_PARAMETERS);

    pInput->mFunction = pFunction ? pFunction : FcUI_Input_emptyFunction;
    pInput->mData = pData;

gError:
    return mError;
}


#endif //_FCUI_INPUT_H_