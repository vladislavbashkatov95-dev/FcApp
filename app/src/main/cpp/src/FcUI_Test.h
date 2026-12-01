#ifndef _FCUI_TEST_H_
#define _FCUI_TEST_H_

#include "FcLibs.h"

#define FCFONT_TEXTURE_HEIGHT	720
#define FCFONT_TEXTURE_WIDTH	1280

typedef struct {
	FcUI_t 				mUI;
	FcUI_Camera_t		mCamera;

	FcGL_Program_t 		mProgram;

	FcGame_Mesh_t 		*mPlane;
	FcGame_Skybox_t		mSkybox;
	//FcGame_Water_t		mWater;


	GLint mMVP_ID;
	GLint mTexture_ID;
	GLint mUseTexture_ID;
	GLfloat mDensity;
} FcUI_Test_t;

static const char* FcUI_test_vertex = GLSL(

precision highp float;

uniform mat4 MVP;

in vec3 aPosition;
in vec2 aTexCoord;
in vec3 aNormCoord;

out vec2 vTexCoord;
out vec3 vNormCoord;

void main(void)
{
    gl_Position = MVP * vec4(aPosition, 1.0);
    vTexCoord = aTexCoord;
    vNormCoord = aNormCoord;
}
);

static const char* FcUI_test_fragment = GLSL(

precision highp float;

in vec2 vTexCoord;
in vec3 vNormCoord;

uniform sampler2D uTexture;  
uniform int uUseTexture;   

out vec4 color;

void main(void)
{
    if (uUseTexture == 0) {
        color = vec4(0.1, 0.15, 0.20, 1.0);
    } else {
        color = texture(uTexture, vTexCoord);
    }

    // Обеспечиваем корректную альфа-смесь
    //if (color.a == 0.0) discard;
}
);


FcError_t pButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2){
	FcError_t mError = FCERROR_NOERROR;
	FcUI_Test_t* mUI = (FcUI_Test_t*)pUI;
	FcUI_Button_t* mButton;
	FcUI_TextView_t* mTextView;
	FcUI_RadioButton_t* mRadioButton;
	switch (type) {
	case FCUI_OBJECT_BUTTON:
		mButton = (FcUI_Button_t*)pData1;
		break;
	case FCUI_OBJECT_TEXTVIEW:
		mTextView = (FcUI_TextView_t*)pData1;
		break;
	case FCUI_OBJECT_RADIOBUTTON:
		mRadioButton = (FcUI_RadioButton_t*)pData1;
		break;
	case FCUI_OBJECT_SLIDER:
        FcUI_Slider_t* mSlider = (FcUI_Slider_t*)pData1;
		if (mSlider->mID == 0){
        	mUI->mDensity = 0.1f + (mSlider->mCurrentValue / 100.0f) * 4.9f;
        	printf("Star Density: %.2f\n", mUI->mDensity);
		}

		break;
	}

	return mError;
}

static size_t UI_test_initGL(FcWindow_t* pWindow, void* data){
	FcError_t mError = FCERROR_NOERROR;
	const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
	FcUI_Test_t* mUI = (FcUI_Test_t*)data;

	FCLIBSSAFECALLF(mError, FcGL_Program(pPlatform_GL, FcUI_test_vertex, NULL, NULL, FcUI_test_fragment, NULL, &mUI->mProgram));

	mUI->mMVP_ID = FcGL_Program_getUniformLocation(pPlatform_GL, &mUI->mProgram, "MVP");
	mUI->mTexture_ID = FcGL_Program_getUniformLocation(pPlatform_GL, &mUI->mProgram, "uTexture");
	mUI->mUseTexture_ID = FcGL_Program_getUniformLocation(pPlatform_GL, &mUI->mProgram, "uUseTexture");

	FCLIBSSAFECALLF(mError, FcGame_Skybox(pWindow, &mUI->mSkybox));
	//FCLIBSSAFECALLF(mError, FcGame_Water(pPlatform_GL, &mUI->mWater));

	FCLIBSSAFECALLF(mError, FcGame_Mesh_plane(&mUI->mPlane, 1, 1, 16384.0, 256.0));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL(pPlatform_GL, &mUI->mProgram, &mUI->mPlane));

	mUI->mCamera = FcUI_Camera(&mUI->mUI.mWindow);
	FcUI_Camera_setPosition(&mUI->mUI.mWindow, &mUI->mCamera, FcVec3f(25, 25, 25));
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	mUI->mDensity = 50.0f;
	//FcGL_Texture_2D(pPlatform_GL, )
gError:
	return mError;
}

static size_t UI_test_drawGL(FcWindow_t* pWindow, void* data) {
	FcError_t mError = FCERROR_NOERROR;
	const FcPlatform_GL_t* mGL = FcWindow_getPlatform_GL(pWindow);
	FcUI_Test_t* mUI = (FcUI_Test_t*)data;
	FcMatrix4x4f_t mMatrix =  FcUI_Camera_GetMVP(&mUI->mCamera);

	FcGL_Program_bind(mGL, &mUI->mProgram);
	FcGL_Program_Uniform_bind_m4(mGL, &mUI->mProgram, mUI->mMVP_ID, &mMatrix.ml );
	FcGL_Program_Uniform_bind_i1(mGL, &mUI->mProgram, mUI->mUseTexture_ID, 1);
	FcGL_Program_Uniform_bind_i1(mGL, &mUI->mProgram, mUI->mTexture_ID, 0);
	
	FCLIBSSAFECALLF(mError, FcGL_Texture_2D_bind(mGL, &mUI->mUI.mRender.mConfig->mData.mGraphics_0.mTexture.mTexture));
	
	FcGame_Mesh_draw_GL(&mUI->mPlane);
	FcGame_Skybox_draw(&mUI->mSkybox, &mUI->mCamera, mUI->mDensity);
	//FcGame_Water_draw(&mUI->mWater, &mUI->mCamera);
gError:
	return mError;
}

static size_t UI_test_freeGL(FcWindow_t* pWindow, void* data){
	FcError_t mError = FCERROR_NOERROR;
	const FcPlatform_GL_t* mGL = FcWindow_getPlatform_GL(pWindow);
	FcUI_Test_t* mUI = (FcUI_Test_t*)data;
	FcGL_Program_free(mGL, &mUI->mProgram);
	FcGame_Mesh_free(pWindow, &mUI->mPlane);
	FCLIBSSAFECALLF(mError, FcGame_Skybox_free(&mUI->mSkybox));
	//FCLIBSSAFECALLF(mError, FcGame_Water_free(&mUI->mWater));
gError:
	return mError;
}

size_t FcUI_testInput(FcUI_Input_data_t* pInput, void* pUI) {
	FcError_t mError = FCERROR_NOERROR;

	FcUI_t* mUI = (FcUI_t*)pUI;

	FcUI_Test_t* mTest = (FcUI_Test_t*)mUI->mInput.mData;

	float mWidth = FcUI_Window_getClientWidth(&mUI->mWindow);
	float mHeight = FcUI_Window_getClientHeight(&mUI->mWindow);



	switch (pInput->mType) {
		case FCUI_INPUT_DEVICE_MOUSE:
			if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Left_PRESS) {
			}
			else if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Right_PRESS) {

			}
			else if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Motion) {

				FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
			}
			break;
		case FCUI_INPUT_DEVICE_TOUCH:
			if (pInput->mEvent.mTouch.touchKeyCode == FCWINDOW_TOUCH_TAP_MOVE) {

				FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mTouch.x, pInput->mEvent.mTouch.y);
			}
			break;
		case FCUI_INPUT_DEVICE_KEYBOARD:
			if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {
				FcUI_Camera_Keyboard(&mTest->mCamera, pInput->mEvent.mKeyboard.keyCode, 1);
				break;
			}
		case FCUI_INPUT_WINDOW_EVENT:
			if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_CREATE) {

				FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, UI_test_initGL, mTest));
				FcUI_GraphicsQueue_sync(&mTest->mUI);
				FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&mTest->mUI, UI_test_drawGL, mTest));

				break;
			}
			else if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_DESTROY) {
				FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, UI_test_freeGL, mTest));
			}
	}

gError:
	return mError;
}

FcError_t FcTest_UI(FcPlatform_t* pPlatform)
{
	FcError_t mError;
	FcWindow_openConsole();

	FcUI_Setting_t mConfig;
	FcUI_Font_Config_t mFontConfig;
	FcUI_Object_TextView_t mTextView;
	FcUI_Object_Button_t mButton;
    FcUI_Object_Slider_t mSlider;
	FcUI_Object_RadioButton_t mRadioButton;
	FcUI_Test_t mUI = { 0 };
    memset(&mFontConfig, 0, sizeof(mFontConfig));
	memset(&mConfig, 0, sizeof(mConfig));
	memset(&mUI, 0, sizeof(mUI));

	mConfig.mWindowConfig.mY = 100;
	mConfig.mWindowConfig.mX = 100;
	mConfig.mWindowConfig.mWidth = 1280;
	mConfig.mWindowConfig.mHeight = 800;
	mConfig.mWindowConfig.mFullscreen = false;
	mConfig.mWindowConfig.mVSync = true;
	mConfig.mWindowConfig.mFunction = FcUI_testInput;
	mConfig.mWindowConfig.mData = &mUI;

	mConfig.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfig.mGraphicsConfig.pResizeWindow = NULL;
	mConfig.mGraphicsConfig.mData = NULL;
	FCLIBSSAFECALLF(mError, FcUI_Object(&mConfig.mObjects));

	mFontConfig.mType = FCUI_FONT_ATLAS_SDF;
	mFontConfig.mData.mBasic.mPixelHeight = 127;
	memcpy(mFontConfig.mDictionary, _T(" ёйцукенгшщзхъфывапролджэячсмитьбю1234567890qwertyuiop[]asdfghjkl:'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./"), sizeof(_T(" ёйцукенгшщзхъфывапролджэячсмитьбю1234567890qwertyuiop[]asdfghjkl:'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./")));
	memcpy(mFontConfig.mFontName, _T("Times New Roman (TrueType)"), sizeof(_T("Times New Roman (TrueType)")));

	FcUI_Object_add_font(&mConfig.mObjects, &mFontConfig);


	for (size_t i = 0; i < 16; i++) {
		mRadioButton.mX = 250 + i * 72;
		mRadioButton.mY = 200;
		mRadioButton.mHeight = 32;
		mRadioButton.mWidth = 64;
		memcpy(mRadioButton.mText, _T("Text Hello"), sizeof(_T("Text Hello")));
		mRadioButton.mFontHeight = 16;
		mRadioButton.mID = i;
		mRadioButton.mDefaultColor = 0xff11ffff;
		mRadioButton.mSelectColor = 0xff335577;
		mRadioButton.mFontColor = 0xffffffff;
		mRadioButton.mType = FCUI_OBJECT_BUTTON;
		mRadioButton.mCallback = pButtonFunc;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_radioButton(&mConfig.mObjects, &mRadioButton));
	}
	for (size_t i = 0; i < 9; i++) {
		mButton.mX =  250 + i * 100;
		mButton.mY =  100;
		mButton.mHeight = 32;
		mButton.mWidth = 80;
		mButton.mFontHeight = 32;
		mButton.mID = i;
		mButton.mDefaultColor = 0x3366ff33;
		mButton.mSelectColor = 0xff116699;
		mButton.mTextColor = 0xffffffff;
		mButton.mText[0] = 32 + i;
		mButton.mText[1] = _T('k') + i;
		mButton.mText[2] = 0;
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = pButtonFunc;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mConfig.mObjects, &mButton));
	}
	for (size_t i = 0; i < 2; i++) {
		mTextView.mX = 250 + i * 250;
		mTextView.mY = 400;
		mTextView.mHeight = 200;
		mTextView.mWidth = 200;
		mTextView.mFontHeight = 64;
		mTextView.mID = i;
		mTextView.mDefaultColor = 0x3366ff33;
		mTextView.mSelectColor = 0xff116699;
		mTextView.mTextColor = 0xffffffff;
		memcpy(mTextView.mText, _T("Hello, World!"), sizeof(_T("Hello, World!")));
		mTextView.mType = FCUI_OBJECT_TEXTVIEW;
		mTextView.mCallback = pButtonFunc;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_textView(&mConfig.mObjects, &mTextView));
    }
    for (size_t i = 0; i < 1; i++) {
        mSlider.mX = 100;
        mSlider.mY = 100;
        mSlider.mHeight = 50;
        mSlider.mWidth = 150;
        mSlider.mID = i;
        mSlider.mMinValue = 0;
        mSlider.mMaxValue = 100;
        mSlider.mCurrentValue = 50;
        mSlider.mDefaultColor = 0x3366ff33;
        mSlider.mTextColor = 0xffffffff;
        mSlider.mSelectColor = 0x55116699;
        mSlider.mType = FCUI_OBJECT_SLIDER;
        mSlider.mCallback = pButtonFunc;
        FCLIBSSAFECALLF(mError, FcUI_Object_add_slider(&mConfig.mObjects, &mSlider));
    }

	
	FCLIBSSAFECALLF(mError, FcUI(&mUI.mUI, pPlatform, &mConfig));

	//for (ptrdiff_t i = 0;i < 10000; i++){

		//FCLIBSSAFECALLF(mError, FcUI_initUI(&mUI.mUI, &mConfig.mObjects, &mConfig.mGraphicsConfig));

		//FCLIBSSAFECALLF(mError, FcUI_setTimer1(&mUI.mUI, 1000, pTimer, &mUI.mUI));


	FCLIBSSAFECALLF(mError, FcUI_dispatch(&mUI.mUI));
		//FCLIBSSAFECALLF(mError, FcUI_killTimer1(&mUI.mUI));


	//}

	FcUI_Object_free(&mConfig.mObjects);
	gError:
	//getchar();
	return mError;
}

#endif //_FCUI_TEST_H_