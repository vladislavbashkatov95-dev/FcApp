#ifndef _FCAUDIO_TEST_H_
#define _FCAUDIO_TEST_H_


typedef struct _FcAudio_test_t {
	FcUI_t 				mUI;
	FcAudio_t			mAudio;
	ptrdiff_t			mSlots[4];

}FcAudio_test_t;

FCDEF FcError_t  FcAudio_test(FcPlatform_t* pPlatform, const TCHAR* pAudioWAV);


FcError_t pButtonFunc_FcAudio_test(FCUI_OBJECT type, void* pAudio, void* pData1, void* pData2) {
	size_t i;
	FcAudio_Error_t mAudioError = FCERROR_NOERROR;
	FcError_t mError = FCERROR_NOERROR;
	FcAudio_test_t* mAudio = (FcAudio_test_t*)pAudio;
	FcUI_Button_t* mButton;
	FcUI_TextView_t* mTextView;
	FcUI_RadioButton_t* mRadioButton;
	FcUI_Slider_t* mSlider;
	switch (type) {
	case FCUI_OBJECT_BUTTON:
		mButton = (FcUI_Button_t*)pData1;
		if (mButton->mID == 0) {
			FCLIBSSAFECALLF(mAudioError, FcAudio(&mAudio->mAudio));
			FCLIBSSAFECALLF(mAudioError, FcAudio_LoadAudio(&mAudio->mAudio, &mAudio->mSlots[0], (TCHAR*)mButton->mData));

			for (i = 0; i < mAudio->mAudio.mAudio.sounds->bufferSizeSamples; i++)
				mAudio->mAudio.mAudio.sounds->buffer[i];

			FCLIBSSAFECALLF(mAudioError, FcAudio_Play(&mAudio->mAudio, mAudio->mSlots[0]));
			Sleep(50000);
			FCLIBSSAFECALLF(mAudioError, FcAudio_Stop(&mAudio->mAudio, mAudio->mSlots[0]));
			FCLIBSSAFECALLF(mAudioError, FcAudio_Shutdown(&mAudio->mAudio));
		}
		break;
	case FCUI_OBJECT_TEXTVIEW:
		mTextView = (FcUI_TextView_t*)pData1;
		break;
	case FCUI_OBJECT_RADIOBUTTON:
		mRadioButton = (FcUI_RadioButton_t*)pData1;
		break;
	case FCUI_OBJECT_SLIDER:
		mSlider = (FcUI_Slider_t*)pData1;


		break;
	}
gError:
	return mError;
}


size_t FcAudio_testInput(FcUI_Input_data_t* pInput, void* pUI) {
	FcError_t mError = FCERROR_NOERROR;
	FcUI_t* mUI = (FcUI_t*)pUI;
	//FcUI_Test_t* mTest = (FcUI_Test_t*)mUI->mInput.mData;
	float mWidth = FcUI_Window_getClientWidth(&mUI->mWindow);
	float mHeight = FcUI_Window_getClientHeight(&mUI->mWindow);
	switch (pInput->mType) {
	case FCUI_INPUT_DEVICE_MOUSE:
		if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Left_PRESS) {
		}
		else if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Right_PRESS) {

		}
		else if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Motion) {

			//FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
		}
		break;
	case FCUI_INPUT_DEVICE_TOUCH:
		if (pInput->mEvent.mTouch.touchKeyCode == FCWINDOW_TOUCH_TAP_MOVE) {

			//FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mTouch.x, pInput->mEvent.mTouch.y);
		}
		break;
	case FCUI_INPUT_DEVICE_KEYBOARD:
		//if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {
		//	FcUI_Camera_Keyboard(&mTest->mCamera, pInput->mEvent.mKeyboard.keyCode, 1);
		//	break;
		//}
	case FCUI_INPUT_WINDOW_EVENT:
		if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_CREATE) {

			//FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, UI_test_initGL, mTest));
			//FcUI_GraphicsQueue_sync(&mTest->mUI);
			//FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&mTest->mUI, UI_test_drawGL, mTest));

			break;
		}
		else if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_DESTROY) {
			//FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, UI_test_freeGL, mTest));
		}
	}

gError:
	return mError;
}

FCDEF FcError_t  FcAudio_test(FcPlatform_t* pPlatform, const TCHAR* pAudioWAV) {
	float mDataGraph[512];

	FcAudio_test_t pAudio;
	FcAudio_Error_t mAudioError;
	FcError_t mError = FCERROR_NOERROR;
	//FCLIBSSAFECALL(mError, (pAudio), FCERROR_INVALID_ARGUMENT);

	FcUI_Setting_t mConfig;
	FcUI_Font_Config_t mFontConfig;
	FcUI_Object_TextView_t mTextView;
	FcUI_Object_Button_t mButton;
	FcUI_Object_Graph_t mGraph;
	FcUI_Object_RadioButton_t mRadioButton;

	memset(&mFontConfig, 0, sizeof(mFontConfig));
	memset(&mConfig, 0, sizeof(mConfig));
	memset(&pAudio, 0, sizeof(pAudio));
	memset(&mGraph, 0, sizeof(mGraph));

	for (size_t i = 0; i < 512; i++) {
		mDataGraph[i] = cos(i * 2 * M_PI / 512);
	}

	mConfig.mWindowConfig.mY = 100;
	mConfig.mWindowConfig.mX = 100;
	mConfig.mWindowConfig.mWidth = 1280;
	mConfig.mWindowConfig.mHeight = 800;
	mConfig.mWindowConfig.mFullscreen = false;
	mConfig.mWindowConfig.mVSync = true;
	mConfig.mWindowConfig.mFunction = FcAudio_testInput;
	mConfig.mWindowConfig.mData = &pAudio;

	mConfig.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfig.mGraphicsConfig.pResizeWindow = NULL;
	mConfig.mGraphicsConfig.mData = NULL;
	FCLIBSSAFECALLF(mError, FcUI_Object(&mConfig.mObjects));

	mFontConfig.mType = FCUI_FONT_ATLAS_SDF;
	mFontConfig.mData.mBasic.mPixelHeight = 127;
	memcpy(mFontConfig.mDictionary, _T(" ёйцукенгшщзхъфывапролджэячсмитьбю1234567890qwertyuiop[]asdfghjkl:'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./"), sizeof(_T(" ёйцукенгшщзхъфывапролджэячсмитьбю1234567890qwertyuiop[]asdfghjkl:'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./")));
	memcpy(mFontConfig.mFontName, _T("Times New Roman (TrueType)"), sizeof(_T("Times New Roman (TrueType)")));

	FcUI_Object_add_font(&mConfig.mObjects, &mFontConfig);

	mButton.mX = 250;
	mButton.mY = 100;
	mButton.mHeight = 32;
	mButton.mWidth = 80;
	mButton.mFontHeight = 32;
	mButton.mID = 0;
	mButton.mDefaultColor = 0x3366ff33;
	mButton.mSelectColor = 0xff116699;
	mButton.mTextColor = 0xffffffff;
	mButton.mText[0] = 32;
	mButton.mText[1] = _T('k');
	mButton.mText[2] = _T('k');
	mButton.mText[3] = 0;
	mButton.mType = FCUI_OBJECT_BUTTON;
	mButton.mCallback = pButtonFunc_FcAudio_test;
	mButton.mData = (void*)pAudioWAV;

	FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mConfig.mObjects, &mButton));

	mGraph.mX = 800;
	mGraph.mY = 400;
	mGraph.mWidth = 1600;
	mGraph.mHeight = 600;
	mGraph.mID = 0;
	mGraph.mText[0] = _T('o');
	mGraph.mText[1] = _T('k');
	mGraph.mText[2] = _T('t');
	mGraph.mText[3] = 0;
	mGraph.mType = FCUI_OBJECT_GRAPH;
	mGraph.mDefaultColor = 0x3366ff33;
	mGraph.mSelectColor = 0xff116699;
	mGraph.mTextColor = 0xffffffff;
	mGraph.mGraphData = mDataGraph;
	mGraph.mGraphLength = 512;
	mGraph.mGraphType = FCUI_TYPE_GRAPH_FLOAT;

	FCLIBSSAFECALLF(mError, FcUI_Object_add_graph(&mConfig.mObjects, &mGraph));

	FCLIBSSAFECALLF(mError, FcUI(&pAudio.mUI, pPlatform, &mConfig));
	FCLIBSSAFECALLF(mError, FcUI_dispatch(&pAudio.mUI));
	FCLIBSSAFECALLF(mError, FcUI_Object_free(&mConfig.mObjects));

gError:
	return mError;
}

#endif //_FCAUDIO_TEST_H_