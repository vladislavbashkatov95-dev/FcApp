#ifndef _FCUI_H_
#define _FCUI_H_

#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Setting.h"

#include "FcUI/FcUI_Window.h"
#include "FcUI/FcUI_Font.h"
#include "FcUI/FcUI_Object.h"
#include "FcUI/FcUI_Config.h"
#include "FcUI/FcUI_View.h"
#include "FcUI/FcUI_View_Field.h"
#include "FcUI/FcUI_Render.h"
#include "FcUI/FcUI_Activity.h"

typedef struct _FcUI_Setting_t {
	FcUI_Graphics_Config_t	mGraphicsConfig;
	FcUI_Window_config_t 	mWindowConfig;
	FcUI_Object_t 			mObjects;
}FcUI_Setting_t;

typedef struct FcUI_t {
	FcUI_Setting_t*			mSettings;
	FcUI_Window_t			mWindow;
	FcUI_Input_t			mInput;
	FcUI_Font_t				mFont;
	FcUI_Config_t			mConfig;
	FcUI_View_t				mView;
	FcUI_View_Field_t		mViewField;
	FcUI_Render_t			mRender;
	FcUI_Activity_t			mActivity;
}FcUI_t;

FCUIDEF FcError_t FcUI_emptyInput(FcUI_Input_data_t* pInput, void* pUI) { return 0;  }

FCUIDEF FcError_t FcUI(FcUI_t* pUI, FcPlatform_t* pPlatform, FcUI_Setting_t* pConfig);
FCUIDEF FcError_t FcUI_dispatch(FcUI_t* pUI);

FCUIDEF FcError_t FcUI_GraphicsQueue_push_funcGL(FcUI_t* pUI, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunc, void* pData);
FCUIDEF FcError_t FcUI_set_drawSceneGL(FcUI_t* pUI, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunc, void* pData);
FCUIDEF FcError_t FcUI_GraphicsQueue_sync(FcUI_t* pUI);
FCUIDEF FcError_t FcUI_setTimer1(FcUI_t* pUI, size_t timeMS, PFNFCWINDOWGLCALLBACKPROC function, void* pData);

FCUIDEF FcError_t FcUI_Window_vSync_Enable(FcUI_t* pUI);
FCUIDEF FcError_t FcUI_Window_vSync_Disable(FcUI_t* pUI);

FCUIDEF FcError_t FcUI_TextView_setText_GL0(FcUI_t* pUI, size_t id, const _TCHAR* pText);



FCUIDEF FcError_t FcUI(FcUI_t* pUI, FcPlatform_t* pPlatform, FcUI_Setting_t* pConfig){
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI && pPlatform && pConfig), FCUI_ERROR_PARAMETERS);

	pUI->mSettings = pConfig;

    FCUISAFECALLF(mError, FcUI_Font(&pUI->mFont, &pConfig->mObjects));
	FCUISAFECALLF(mError, FcUI_Input(&pUI->mInput, pConfig->mWindowConfig.mFunction, pConfig->mWindowConfig.mData));
	FCUISAFECALLF(mError, FcUI_Window(&pUI->mWindow, pPlatform, &pConfig->mWindowConfig, (void*)pUI));
gError:
	return mError;
}


FCUIDEF FcError_t FcUI_setTimer1(FcUI_t* pUI, size_t timeMS, PFNFCWINDOWGLCALLBACKPROC function, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI && function), FCUI_ERROR_PARAMETERS);

	FCUISAFECALLF(mError, FcWindow_setTimer1(&pUI->mWindow.mWindow, timeMS, function, pData));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_killTimer1(FcUI_t* pUI) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);

	FCUISAFECALLF(mError, FcWindow_killTimer1(&pUI->mWindow.mWindow));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_dispatch(FcUI_t* pUI) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcUI_Window_dispatch(&pUI->mWindow));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_GraphicsQueue_push_funcGL(FcUI_t* pUI, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunc, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(FcUI_Window_getWindow(&pUI->mWindow), pFunc, pData));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_GraphicsQueue_sync(FcUI_t* pUI) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_sync_GL(FcUI_Window_getWindow(&pUI->mWindow)));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_set_drawSceneGL(FcUI_t* pUI, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC pFunc, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI && pFunc), FCUI_ERROR_PARAMETERS);
	FcUI_Raster_set_RenderScene(FcUI_Render_getRaster(&pUI->mRender), pFunc, pData);
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_vSync_Enable(FcUI_t* pUI) {
	FcError_t mWindowError;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_vSync_Enable(&pUI->mWindow.mWindow));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_vSync_Disable(FcUI_t* pUI) {
	FcError_t mWindowError;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcWindow_vSync_Disable(&pUI->mWindow.mWindow));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Window_callbackWindow(size_t uMSG, size_t wParam, size_t lParam, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FcUI_Input_data_t mData;
	FcUI_t* mUI = (FcUI_t*)pData;
	FcWindow_t* mWindow;

	switch (uMSG) {

	case FCWINDOW_EVENT_RESIZE:
		mData.mEvent.mEvent.uMsg = FCWINDOW_EVENT_RESIZE;
		mData.mEvent.mEvent.wParam = wParam;
		mData.mEvent.mEvent.lParam = lParam;
		mData.mType = FCUI_INPUT_WINDOW_EVENT;

		mWindow = &mUI->mWindow.mWindow;
		mUI->mConfig.mResizeWindow(wParam, lParam, mWindow, mUI->mConfig.mGraphicsData);

		FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));
		break;
	case FCWINDOW_EVENT_PAINT:break;
	case FCWINDOW_EVENT_TIMER:break;
	case FCWINDOW_EVENT_DESTROY: {
		mData.mEvent.mEvent.uMsg = FCWINDOW_EVENT_DESTROY;
		mData.mEvent.mEvent.wParam = wParam;
		mData.mEvent.mEvent.lParam = lParam;
		mData.mType = FCUI_INPUT_WINDOW_EVENT;

		FCUISAFECALL(mError, (mUI), FCUI_ERROR_PARAMETERS);

		FCUISAFECALLF(mError, FcUI_Render_free(&mUI->mRender));
		FCUISAFECALLF(mError, FcUI_GraphicsQueue_sync(mUI));
		FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));
		FCUISAFECALLF(mError, FcUI_Activity_free(&mUI->mActivity));
		FCUISAFECALLF(mError, FcUI_View_Field_free(&mUI->mViewField));
		FCUISAFECALLF(mError, FcUI_View_free(&mUI->mView));
		FCUISAFECALLF(mError, FcUI_Config_free(&mUI->mConfig));
		FCUISAFECALLF(mError, FcUI_Font_free(&mUI->mFont));
		FCUISAFECALLF(mError, FcUI_Window_free(&mUI->mWindow));

		break;
	}

	case FCWINDOW_EVENT_CREATE: {
		mData.mEvent.mEvent.uMsg = FCWINDOW_EVENT_CREATE;
		mData.mEvent.mEvent.wParam = wParam;
		mData.mEvent.mEvent.lParam = lParam;
		mData.mType = FCUI_INPUT_WINDOW_EVENT;

		FCUISAFECALL(mError, (mUI), FCUI_ERROR_PARAMETERS);
		FCUISAFECALL(mError, (mUI->mSettings), FCUI_ERROR_PARAMETERS);

		FCUISAFECALLF(mError, FcUI_Config(mUI,		mUI->mSettings));
		FCUISAFECALLF(mError, FcUI_View(mUI,		mUI->mSettings));
		FCUISAFECALLF(mError, FcUI_View_Field(mUI,	mUI->mSettings));
		FCUISAFECALLF(mError, FcUI_Render(mUI,		mUI->mSettings));
		FCUISAFECALLF(mError, FcUI_Activity(mUI,	mUI->mSettings));

		FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));
		break;

	}
    case FCWINDOW_TOUCH_TAP_PRESS:
    case FCWINDOW_TOUCH_TAP_RELEASE:
    case FCWINDOW_TOUCH_TAP_MOVE:
    case FCWINDOW_TOUCH_TAPS_PRESS:
    case FCWINDOW_TOUCH_TAPS_ONE_RELEASE:
        mData.mEvent.mTouch.touchKeyCode = uMSG;
        mData.mEvent.mTouch.x = wParam;
        mData.mEvent.mTouch.y = lParam;
        mData.mType = FCUI_INPUT_DEVICE_MOUSE;

        if (FcUI_Activity_init(&mUI->mActivity))
            mError = FcUI_Activity_touch(&mUI->mActivity, mUI, &mUI->mWindow, &mUI->mViewField, uMSG, wParam, lParam);
        if (!mUI->mActivity.mActivitySelect)
            FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));
        break;
	case FCWINDOW_MOUSE_Left_PRESS:
	case FCWINDOW_MOUSE_Left_Double_PRESS:
	case FCWINDOW_MOUSE_Right_PRESS:
	case FCWINDOW_MOUSE_Right_Double_PRESS:
	case FCWINDOW_MOUSE_Middle_PRESS:
	case FCWINDOW_MOUSE_Forward_PRESS:
	case FCWINDOW_MOUSE_Back_PRESS:
	case FCWINDOW_MOUSE_Left_RELEASE:
	case FCWINDOW_MOUSE_Right_RELEASE:
	case FCWINDOW_MOUSE_Middle_RELEASE:
    case FCWINDOW_MOUSE_Forward_RELEASE:
	case FCWINDOW_MOUSE_Back_RELEASE:
	case FCWINDOW_MOUSE_ScrollUp:
	case FCWINDOW_MOUSE_ScrollDown:
	case FCWINDOW_MOUSE_Motion: {
		mData.mEvent.mMouse.mouseKeyCode = uMSG;
		mData.mEvent.mMouse.x = wParam;
		mData.mEvent.mMouse.y = lParam;
		mData.mType = FCUI_INPUT_DEVICE_MOUSE;

		if (FcUI_Activity_init(&mUI->mActivity))
			mError = FcUI_Activity_mouse(&mUI->mActivity, mUI, &mUI->mWindow, &mUI->mViewField, uMSG, wParam, lParam);
		if (!mUI->mActivity.mActivitySelect)
			FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));


		break;
	}
	case FCWINDOW_KEYBOARD_RELEASE:
	case FCWINDOW_KEYBOARD_PRESS: {
		mData.mEvent.mKeyboard.keyEvent = uMSG;
		mData.mEvent.mKeyboard.keyCode = wParam;
		mData.mType = FCUI_INPUT_DEVICE_KEYBOARD;

		if (FcUI_Activity_init(&mUI->mActivity))
			FcUI_Activity_keyboard(&mUI->mActivity, wParam, uMSG);

		FCUISAFECALLF(mError, mUI->mInput.mFunction(&mData, mUI->mInput.mData));

		break;
	}
	}

	gError:
	return mError;
}


FCUIDEF FcError_t FcUI_TextView_setText_GL0(FcUI_t* pUI, size_t id, const _TCHAR* pText) {
	size_t i, j;
	FcUI_View_Vertex_Array_Info_GL0_t mArray;
	FcUI_TextView_t* pTextView;
	FcUI_View_Graphics_GL_0_t* mView;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	mView = &pUI->mView.mData.mGraphics_GL_0;

	for (i = 0; i < mView->mNumberObjects; i++) {
		if (mView->mDrawElement2Info[i].mTypeObject == FCUI_OBJECT_TEXTVIEW) {
			if (mView->mDrawElement2Info[i].mObject.mTextView.mID == id) {
				pTextView = &mView->mDrawElement2Info[i].mObject.mTextView;
				FCUISAFECALLF(mError, FcUI_TextView_setText(pTextView, pText));
				mArray.mVertex = (float(*)[6][3][4])FcUI_Buffer_Array_v3_GL_getData(&pUI->mActivity.mData.mGraphics_GL_0.mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
				mArray.mOffsetVertex = mView->mDrawElement2Info[i].mOffsetVertex;

				FcUI_TextView_Rectangle_Array_v2f_GL_0(pTextView, &pUI->mFont, &mArray);
				FCUISAFECALLF(mError, FcUI_Buffer_Array_v3_GL_sync(&pUI->mActivity.mData.mGraphics_GL_0.mTypeConfig->mData.mGraphics_0.mBuffer0));
			}
		}
	}
gError:
	return mError;
}

#include "FcUI/FcUI_Config/FcUI_Config_Definition.h"
#include "FcUI/FcUI_View/FcUI_View_Definition.h"
#include "FcUI/FcUI_View_Field/FcUI_View_Field_Definition.h"
#include "FcUI/FcUI_Render/FcUI_Render_Definition.h"
#include "FcUI/FcUI_Activity/FcUI_Activity_Definition.h"

#endif //_FCUI_H_