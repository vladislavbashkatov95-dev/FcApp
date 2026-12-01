#ifndef _ZUMA_H_
#define _ZUMA_H_

#include "FcLibs.h"
#include "Zuma_Program.h"

typedef enum _Zuma_e {
	ZUMA_MENU_START = 1,
	ZUMA_MENU_SETTING = 2,
	ZUMA_MENU_EXIT = 4,
	ZUMA_MENU_BACK,
	ZUMA_MENU_VSYNC
}Zuma_e;

typedef struct _Zuma_t {
	FcUI_t					mUI;
	FcGame_Program_t		mProgram;
	FcUI_Camera_t			mCamera;
	FcGame_Skybox_t			mSkybox;
	FcGame_Water_t			mWater;
	//FcGame_Terrain_t		mTerrain;
	Zuma_Program_t          mZumaProgram;
	GLint					mVsync;
}Zuma_t;

FCDEF FcError_t Zuma(FcPlatform_t* pPlatform);
FCDEF FcError_t Zuma_free(Zuma_t* pZuma);

FCDEF FcError_t Zuma_Menu(Zuma_t* pZuma);
FcError_t Zuma_Menu_Game(Zuma_t* pZuma);
FCDEF FcError_t Zuma_Menu_Setting(Zuma_t* pZuma);

FcError_t Zuma_Input(FcUI_Input_data_t* pInput, void* pZuma) {
	Zuma_t* mTest = (Zuma_t*)pZuma;

	switch (pInput->mType) {
	case FCUI_INPUT_DEVICE_MOUSE:
			FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
		switch (pInput->mEvent.mMouse.mouseKeyCode) {
		case FCWINDOW_MOUSE_Left_PRESS:


			break;
		case FCWINDOW_MOUSE_Motion:
		case FCWINDOW_MOUSE_ScrollUp:
			break;
		case FCWINDOW_MOUSE_ScrollDown:
			break;
		}
		break;
	case FCUI_INPUT_DEVICE_KEYBOARD:
		if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {
			FcUI_Camera_Keyboard(&mTest->mCamera, pInput->mEvent.mKeyboard.keyCode, 1);
			break;
		}
	}
	return FCERROR_NOERROR;
}

FcError_t Zuma_ButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2) {
	FcError_t mError = FCERROR_NOERROR;
	FcUI_t* mUI = (FcUI_t*)pUI;
	Zuma_t* pZuma = (Zuma_t*)pData2;
	FcUI_Button_t* mButton;
	FcUI_RadioButton_t* mRadioButton;
	FcUI_TextView_t* mTextView;

	switch (type) {
	case FCUI_OBJECT_BUTTON:
		mButton = (FcUI_Button_t*)pData1;
		if (mButton->mID == ZUMA_MENU_START) {
			Zuma_Menu_Game(pZuma);
		}
		else if (mButton->mID == ZUMA_MENU_SETTING) {
			Zuma_Menu_Setting(pZuma);
		}
		else if (mButton->mID == ZUMA_MENU_BACK) {
			Zuma_Menu(pZuma);
		}
		else if (mButton->mID == ZUMA_MENU_EXIT) {
			Zuma_free(pZuma);
		}
		break;
	case FCUI_OBJECT_TEXTVIEW:
		mTextView = (FcUI_TextView_t*)pData1;
		break;
	case FCUI_OBJECT_RADIOBUTTON:
		mRadioButton = (FcUI_RadioButton_t*)pData1;
		if (mRadioButton->mID == ZUMA_MENU_VSYNC) {
			if (pZuma->mVsync == FCUI_ACTIVITY_RADIOBUTTON_ENABLE) {
				FcUI_Window_vSync_Enable(mUI);
				pZuma->mVsync = FCUI_ACTIVITY_RADIOBUTTON_DISABLE;
			}
			else {
				FcUI_Window_vSync_Disable(mUI);
				pZuma->mVsync = FCUI_ACTIVITY_RADIOBUTTON_ENABLE;
			}
		}
		break;
	}
	return mError;
}

size_t Zuma_drawGL(FcWindow_t* pWindow, void* data) {
	Zuma_t* mTest = (Zuma_t*)data;
	const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

	//FcGame_Program_bind(&mTest->mProgram);

	//FcGL_Texture_2D_bind(pPlatform_GL, &mTest->mTexture);

	//FcGame_Program_setMVP(&mTest->mProgram, &mTest->mCamera);


	FcGame_Skybox_draw(&mTest->mSkybox, &mTest->mCamera, 10);
	//FcGame_Mesh_draw(&mTest->mTerrain);
	//FcGame_Water_draw(&mTest->mWater, &mTest->mCamera);	// Setup orthographic projection for NDC rendering
	FcMatrix4x4f_t projection = FcMatrix4x4f_ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
	
	// Draw sun at top-right corner (NDC: 0.8, 0.8)
	Zuma_Program_use(&mTest->mZumaProgram);
	

	Zuma_Program_setTesselationFactor(&mTest->mZumaProgram, 4);
	Zuma_Program_setLightPosition(&mTest->mZumaProgram, FcVec3f(100,100,100));
	Zuma_Program_setCameraPosition(&mTest->mZumaProgram, mTest->mCamera.mPosition);
	Zuma_Program_setViewMatrix(&mTest->mZumaProgram, FcUI_Camera_GetViewMatrix(&mTest->mCamera));

	Zuma_Program_setMVP_Matrix(&mTest->mZumaProgram, FcUI_Camera_GetMVP(&mTest->mCamera));
	//FcGame_Terrain_draw(pPlatform_GL, &mTest->mTerrain);

	return 0;
}

FCDEF FcError_t Zuma_Menu_GameGL(FcWindow_t* pWindow, void* pZuma) {
	FcError_t	mWindowError;
	const FcPlatform_GL_t* pPlatform_GL;
	//FcGame_vBSurface_t* mVBSurface;

	Zuma_t* mTest = (Zuma_t*)pZuma;

	pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);

	FcUI_Camera_setPosition(&mTest->mUI.mWindow, &mTest->mCamera, FcVec3f(0, 100, -100));

	//FCLIBSSAFECALLF(mWindowError, FcGame_Mesh_plane(&mTest->mTerrain, 100, 100, 5, 5));

	FCLIBSSAFECALLF(mWindowError, Zuma_Program(pPlatform_GL, &mTest->mZumaProgram));

	//FCLIBSSAFECALLF(mWindowError, FcGame_Terrain(&mVBSurface, 10, 2, 4, 2));
	//FCLIBSSAFECALLF(mWindowError, FcGame_Terrain_GL(pPlatform_GL, &mTest->mTerrain, &mTest->mZumaProgram.mProgram, &mVBSurface));

	FCLIBSSAFECALLF(mWindowError, FcGame_Skybox(pWindow, &mTest->mSkybox));
	FCLIBSSAFECALLF(mWindowError, FcGame_Water(pPlatform_GL, &mTest->mWater));


	//FCLIBSSAFECALLF(mWindowError, FcGame_Mesh_GL(pPlatform_GL, &mTest->mProgram, &mTest->mTerrain));

	glEnable(GL_DEPTH_TEST);

	FCLIBSSAFECALLF(mWindowError, FcUI_set_drawSceneGL(&mTest->mUI, Zuma_drawGL, mTest));
gError:
	//FCLIBSSAFECALLF(mWindowError, FcGame_Terrain_free(&mVBSurface));
	return mWindowError;
}

FcError_t Zuma_Menu_Game(Zuma_t* pZuma) {

	FcError_t mError;
	FcUI_Graphics_Config_t mConfigSetting;
	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = NULL;
	mConfigSetting.mData = NULL;
	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pZuma->mUI, NULL, &mConfigSetting));

	FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pZuma->mUI, Zuma_Menu_GameGL, pZuma));



gError:
	return mError;
}
FCDEF FcError_t Zuma_Menu_Setting(Zuma_t* pZuma) {
	FcUI_Object_Button_t mButton;
	FcUI_Object_RadioButton_t mRadioButton;
	FcUI_Object_t mUI_Objects;
	FcUI_Graphics_Config_t mConfigSetting;
	FcError_t mError;
	const _TCHAR* mText[] = {
		_T("Back"),
		_T("vSync")
	};
	size_t mID_MENU[] = {
		ZUMA_MENU_BACK,
		ZUMA_MENU_VSYNC,
	};
	size_t mLength[] = {
		sizeof(_T("Back")),
		sizeof(_T("vSync"))
	};
	memset(&mUI_Objects, 0, sizeof(mUI_Objects));
	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Objects));

	mError = FCERROR_NOERROR;
	for (size_t i = 0; i < 1; i++) {
		mButton.mX = 100;
		mButton.mY = 100 + i * 50;
		mButton.mHeight = 34;
		mButton.mWidth = 100;
		mButton.mFontHeight = 16;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = FcBlueGreyA700;
		mButton.mSelectColor = 0x00116699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = Zuma_ButtonFunc;
		mButton.mData = pZuma;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
	}
	
	for (size_t i = 1; i < 2; i++) {
		mRadioButton.mX = 200;
		mRadioButton.mY = 50 + i * 50;
		mRadioButton.mHeight = 30;
		mRadioButton.mWidth = 90;
		mRadioButton.mFontHeight = 16;
		mRadioButton.mID = mID_MENU[i];
		mRadioButton.mDefaultColor = FcBlueGreyA700;
		mRadioButton.mSelectColor = 0x00116699;
		mRadioButton.mFontColor = 0xffffffff;
		memcpy(mRadioButton.mText, mText[i], mLength[i]);
		mRadioButton.mType = FCUI_OBJECT_RADIOBUTTON;
		mRadioButton.mCallback = Zuma_ButtonFunc;
		mRadioButton.mData = pZuma;
		mRadioButton.mStatus = pZuma->mVsync;
		FCUISAFECALLF(mError, FcUI_Object_add_radioButton(&mUI_Objects, &mRadioButton));
	}

	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = NULL;
	mConfigSetting.mData = NULL;

	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pZuma->mUI, &mUI_Objects, &mConfigSetting));
gError:
	FcUI_Object_free(&mUI_Objects);
	return mError;
}

FCDEF FcError_t Zuma_Menu(Zuma_t* pZuma) {
	FcUI_Object_Button_t mButton;
	FcUI_Object_t mUI_Objects;
	FcUI_Graphics_Config_t mConfigSetting;
	FcError_t mError;
	const _TCHAR* mText[] = {
		_T("Start"),
		_T("Setting"),
		_T("Exit")
	};
	size_t mID_MENU[] = {
		ZUMA_MENU_START,
		ZUMA_MENU_SETTING,
		ZUMA_MENU_EXIT
	};
	size_t mLength[] = {
		sizeof(_T("Start")),
		sizeof(_T("Setting")),
		sizeof(_T("Exit"))
	};
	memset(&mUI_Objects, 0, sizeof(mUI_Objects));

	FCLIBSSAFECALL(mError, (pZuma), FCERROR_INVALID_ARGUMENT);

	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Objects));

	for (size_t i = 0; i < 3; i++) {
		mButton.mX = 100;
		mButton.mY = 150 - i * 50;
		mButton.mHeight = 34;
		mButton.mWidth = 100;
		mButton.mFontHeight = 16;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0x55449911;
		mButton.mSelectColor = 0x00116699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = Zuma_ButtonFunc;
		mButton.mData = pZuma;
		FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
	}

	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = NULL;
	mConfigSetting.mData = NULL;

	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pZuma->mUI, &mUI_Objects, &mConfigSetting));
gError:
	FcUI_Object_free(&mUI_Objects);
	return mError;
}

FCDEF FcError_t Zuma(FcPlatform_t* pPlatform) {
	FcUI_Setting_t mUI_Config;
	FcUI_Font_Config_t mFontConfig;
	FcUI_Object_Button_t mButton;
	FcError_t mError = FCERROR_NOERROR;
	Zuma_t pZuma = { 0 };
	const _TCHAR* mText[] = {
		_T("Start"),
		_T("Setting"),
		_T("Exit")
	};
	size_t mID_MENU[] = {
		ZUMA_MENU_START,
		ZUMA_MENU_SETTING,
		ZUMA_MENU_EXIT
	};
	size_t mLength[] = {
		sizeof(_T("Start")),
		sizeof(_T("Setting")),
		sizeof(_T("Exit"))
	};

	mUI_Config.mWindowConfig.mY = 100;
	mUI_Config.mWindowConfig.mX = 100;
	mUI_Config.mWindowConfig.mWidth = 1280;
	mUI_Config.mWindowConfig.mHeight = 720;
	mUI_Config.mWindowConfig.mVSync = false;
	mUI_Config.mWindowConfig.mFullscreen = false;
	mUI_Config.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mUI_Config.mGraphicsConfig.pResizeWindow = NULL;
	mUI_Config.mGraphicsConfig.mData = NULL;
	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Config.mObjects));

	mFontConfig.mType = FCUI_FONT_ATLAS_SDF;
	mFontConfig.mData.mBasic.mPixelHeight = 128;
	memcpy(mFontConfig.mDictionary, TEXT("BackvSync"), sizeof(TEXT("BackvSync")));
	memcpy(mFontConfig.mFontName, TEXT("C:\\Windows\\Fonts\\Inkfree.ttf"), sizeof(TEXT("C:\\Windows\\Fonts\\Inkfree.ttf")));

	FcUI_Object_add_font(&mUI_Config.mObjects, &mFontConfig);

	for (size_t i = 0; i < 3; i++) {
		mButton.mX = 100;
		mButton.mY = 150 - i * 50;
		mButton.mHeight = 34;
		mButton.mWidth = 100;
		mButton.mFontHeight = 16;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0x55449911;
		mButton.mSelectColor = 0xffaa6699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = Zuma_ButtonFunc;
		mButton.mData = &pZuma;
		FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Config.mObjects, &mButton));
	}



	FCLIBSSAFECALLF(mError, FcUI(&pZuma.mUI, pPlatform, &mUI_Config));
	//FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pZuma.mUI, Zuma_initGL, &mBird));
	//FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&mBird.mUI, Zuma_drawGL, &mBird));
	FCLIBSSAFECALLF(mError, FcUI_dispatch(&pZuma.mUI));
	FCLIBSSAFECALLF(mError, Zuma_free(&pZuma));

gError:
	FCLIBSSAFECALLF(mError, FcUI_Object_free(&mUI_Config.mObjects));
	return mError;
}


FCDEF FcError_t Zuma_free(Zuma_t* pZuma) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pZuma), FCERROR_INVALID_ARGUMENT);

	//FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pZuma->mUI, Zuma_freeGL, pZuma));
	//FCLIBSSAFECALLF(mError, FcUI_free(&pZuma->mUI));

gError:
	return mError;
}




#endif //ZUMA_H