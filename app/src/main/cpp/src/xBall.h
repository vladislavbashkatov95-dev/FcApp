#ifndef _XBALL_H_
#define _XBALL_H_

typedef enum _xBall_e {
	XBALL_MENU_START = 1,
	XBALL_MENU_SETTING = 2,
	XBALL_MENU_EXIT = 4,
	XBALL_MENU_BACK,
	XBALL_MENU_SCORE,
	XBALL_MENU_VSYNC
}xBall_e;

typedef struct _xBall_t {
	FcNN_t* mNN;

	FcAudio_t			mAudio;
	FcUI_t              mUI;
	FcGL_Program_t      mProgram;
	FcGame_Mesh_t* mMesh;

	FcUI_Camera_t       mCamera;
	GLint               mVSync;
	GLint               mMVP;
	GLint				mWorldSize;
	GLint               mModel;
	GLint               mMouse;
	GLint				mTimer;
	GLint               mPlayers;
	FcGame_Ball2d_worldSize_t     mBorder;
	FcGame_Ball2d_collision_t           mPoint[3];
}xBall_t;

FCDEF FcError_t xBall(FcPlatform_t* pPlatform);

static const char* xBall_vertex = GLSL(
	in vec3 aPosition;
in vec2 aTexCoord;
in vec3 aNormCoord;

uniform mat4 MVP;
uniform mat4 uModel;
uniform vec2 uPlayers[3];
uniform vec2 uMouse;
uniform vec4 uWorldSize;

out vec4 fWorldSize;
out vec2 fMouse;
out vec2 fPlayers[3];

void main(void)
{
	fWorldSize = uWorldSize;
	fMouse = uMouse;
	for (int i = 0; i < 3; i++) {
		fPlayers[i] = uPlayers[i];
	}
	gl_Position = MVP * uModel * vec4(aPosition, 1.0);
}
);

static const char* xBall_fragment = GLSL(

	in vec2 fMouse;
in vec4 fWorldSize;
in vec2 fPlayers[3];
uniform float currentTimer;
out vec4 color;

const float GAUSSIAN_FALLOFF = 0.1;
const vec3 BG_COLOR = vec3(0.5, 0.2, 0.5);

vec4 drawAnimatedCircle(vec2 center, vec2 point, float radius, vec3 color, float time, bool isColliding) {
	float pulseRadius = radius * (1.0 + 0.2 * sin(time * 3.0));
	if (isColliding) {
		pulseRadius *= 1.3;
		pulseRadius += 2.0 * sin(time * 2.0);
	}
	float alphaMod = 0.8 + 0.2 * cos(time * 2.5);
	if (isColliding) {
		alphaMod *= 1.5;
	}

	vec2 diff = point - center;
	float dist = length(diff);
	float distanceFromRadius = abs(dist - pulseRadius);

	float innerAlpha = exp(-distanceFromRadius * distanceFromRadius * GAUSSIAN_FALLOFF * 2.0) * alphaMod;
	vec3 innerColor = color * innerAlpha * 1.8;

	vec3 haloColor = vec3(0.0);
	float haloAlpha = 0.0;
	if (isColliding) {
		haloAlpha = exp(-distanceFromRadius * 0.3) * 0.6 * alphaMod;
		haloColor = vec3(1.0, 0.8, 0.3) * haloAlpha;
	}
	else {
		haloAlpha = exp(-distanceFromRadius * 0.5) * 0.3 * alphaMod;
		haloColor = vec3(1.0, 1.0, 0.8) * haloAlpha;
	}

	vec3 finalColor = innerColor + haloColor;
	float finalAlpha = innerAlpha + haloAlpha;
	return vec4(finalColor, finalAlpha);
}

bool checkCollision(vec2 pos1, vec2 pos2, float collisionRadius) {
	return length(pos1 - pos2) < collisionRadius;
}

vec4 drawBorder(vec2 fragCoord, vec2 center, vec2 size, float borderWidth, float cornerRadius, vec3 bgColor, float time) {
	vec2 halfSize = size * 0.5;
	vec2 pos = abs(fragCoord - center);
	vec2 edgeDist = max(pos - halfSize + borderWidth * 0.5, 0.0);
	float rectDist = max(edgeDist.x, edgeDist.y);
	vec2 cornerPos = max(pos - halfSize + cornerRadius, 0.0);
	float radiusDist = max(length(cornerPos) - cornerRadius, 0.0);
	float finalDist = min(rectDist, radiusDist);
	float falloff = 0.1;
	float alpha = exp(-finalDist * finalDist * falloff);
	float gradientFactor = 1.0 - clamp(finalDist * 0.05, 0.0, 1.0);
	vec3 gradientColor = mix(bgColor * 1.6, bgColor * 0.8, gradientFactor);
	return vec4(gradientColor, alpha);
}

void main() {
	vec2 mScreenCoord = gl_FragCoord.xy;
	color = vec4(0.0);

	color = drawBorder(
		mScreenCoord,
		vec2(fWorldSize.x, fWorldSize.y),
		vec2(fWorldSize.z, fWorldSize.w),
		20.0,
		30.0,
		BG_COLOR,
		currentTimer
	);

	const vec3 playerColors[3] = vec3[3](
		vec3(0.8, 0.2, 0.2),
		vec3(0.2, 0.8, 0.2),
		vec3(0.2, 0.2, 0.8)
		);

	const float COLLISION_RADIUS = 35.0;

	bool playerCollisions[3];
	for (int i = 0; i < 3; i++) {
		playerCollisions[i] = false;
	}

	for (int i = 0; i < 3; i++) {
		for (int j = i + 1; j < 3; j++) {
			if (checkCollision(fPlayers[i], fPlayers[j], COLLISION_RADIUS)) {
				playerCollisions[i] = true;
				playerCollisions[j] = true;
			}
		}
	}

	for (int i = 0; i < 3; i++) {
		vec4 circleColor = drawAnimatedCircle(
			mScreenCoord,
			fPlayers[i],
			16.0,
			playerColors[i],
			currentTimer,
			playerCollisions[i]
		);
		color = mix(color, circleColor, circleColor.a);

		if (color.r >= 1.0 && color.g >= 1.0 && color.b >= 1.0) {
			break;
		}
	}
	color.rgb = min(color.rgb, 1.0);
}
);

FcError_t xBall_ButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2);
FCDEF FcError_t xBall_free(xBall_t* pBall);

FcError_t xBall_Input(FcUI_Input_data_t* pInput, void* pZuma) {
	xBall_t* mTest = (xBall_t*)pZuma;

	switch (pInput->mType) {
	case FCUI_INPUT_DEVICE_MOUSE:
		//FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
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

FCDEF FcError_t xBall_initGL(FcWindow_t* pWindow, void* pTest) {
	size_t i;
	FcError_t	mWindowError;
	const FcPlatform_GL_t* pPlatform_GL;
	FcGL_Texture_2D_Config_t mConfig;
	FcGL_Buffer_Array_setting_v2_t mSetting;
	xBall_t* mTest = (xBall_t*)pTest;
	pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
	FCLIBSSAFECALLF(mWindowError, FcGL_Program(pPlatform_GL, xBall_vertex, NULL, NULL, xBall_fragment, NULL, &mTest->mProgram));
	mTest->mMVP = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "MVP");

	mTest->mModel = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "uModel");
	mTest->mMouse = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "uMouse");
	mTest->mWorldSize = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "uWorldSize");

	mTest->mTimer = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "currentTimer");

	mTest->mPlayers = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "uPlayers");

	FCLIBSSAFECALLF(mWindowError, FcGame_Mesh_plane(&mTest->mMesh, 2, 2, 105, 55));

	FCLIBSSAFECALLF(mWindowError, FcGame_Mesh_GL(pPlatform_GL, &mTest->mProgram, &mTest->mMesh));

	//FCLIBSSAFECALLF(mWindowError, FcGame_Skybox(pPlatform_GL, &mTest->mSkybox));

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	//glEnable(GL_DEPTH_TEST);
	//glEnable(GL_BLEND);
	//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	for (i = 0; i < 3; i++) {
		mTest->mPoint[i].mCircle.mPosition.m[0] = 1000 * rand() / RAND_MAX;
		mTest->mPoint[i].mCircle.mPosition.m[1] = 600 * rand() / RAND_MAX;
		mTest->mPoint[i].mVel = FcVec2f(0, 0);//FcVec2f(800 * rand() / RAND_MAX, 800 * rand() / RAND_MAX);
		mTest->mPoint[i].mCircle.mRadius = 16;
		mTest->mPoint[i].mCircle.mMass = 16;
	}

	mTest->mBorder.mHeightBorder0 = 20;
	mTest->mBorder.mHeightBorder1 = FcWindow_getClientHeight(pWindow) - 20;
	mTest->mBorder.mWidthBorder0 = 20 + 50;
	mTest->mBorder.mWidthBorder1 = FcWindow_getClientWidth(pWindow) - 20;

gError:
	return mWindowError;
}

size_t xBall_drawGL(FcWindow_t* pWindow, void* data) {
	float mX, mY, mWidth, mHeight;
	FcMatrix4x4f_t mMVP, mModel;
	GLfloat mData[3][2], mTestData[2];
	size_t i, j;
	xBall_t* mTest = (xBall_t*)data;
	const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
	mMVP = FcUI_Camera_GetMVP(&mTest->mCamera);
	mModel = FcMatrix4x4f_identity();

	mX = (mTest->mBorder.mWidthBorder0 + mTest->mBorder.mWidthBorder1) / 2;
	mY = (mTest->mBorder.mHeightBorder0 + mTest->mBorder.mHeightBorder1) / 2;
	mWidth = mTest->mBorder.mWidthBorder1 - mTest->mBorder.mWidthBorder0;
	mHeight = mTest->mBorder.mHeightBorder1 - mTest->mBorder.mHeightBorder0;

	//FcGame_Skybox_draw(&mTest->mSkybox, &mTest->mCamera);

	FcGL_Program_bind(pPlatform_GL, &mTest->mProgram);
	FcGL_Program_Uniform_bind_m4(pPlatform_GL, &mTest->mProgram, mTest->mMVP, &mMVP.ml);

	FcGL_Program_Uniform_bind_m4(pPlatform_GL, &mTest->mProgram, mTest->mModel, &mModel.ml);
	//FcGL_Program_Uniform_bind_f1(pPlatform_GL, &mTest->mProgram, mTest->mTimer, (float)pWindow->mWindow.mLastTime.QuadPart / 10000000);
	FcGL_Program_Uniform_bind_f2(pPlatform_GL, &mTest->mProgram, mTest->mMouse, FcWindow_getMouse_X(pWindow), FcWindow_getMouse_Y(pWindow));
	FcGL_Program_Uniform_bind_f4(pPlatform_GL, &mTest->mProgram, mTest->mWorldSize, mX, mY, mWidth, mHeight);

	for (i = 0; i < 3; i++) {
		mData[i][0] = mTest->mPoint[i].mCircle.mPosition.m[0];
		mData[i][1] = mTest->mPoint[i].mCircle.mPosition.m[1];
	}

	float* mOutput = FcNN_forward(mTest->mNN, &mData[0][0], 6);

	FcGL_Program_Uniform_bind_fv2(pPlatform_GL, &mTest->mProgram, mTest->mPlayers, 3, &mData[0][0]);

	FcGame_Ball2d_mouseBall(mTest->mPoint, 2, 3, mData[2][0] + mOutput[0] * 1000, mData[2][1] + mOutput[1] * 1000, 10000);

	FcGame_Ball2d_mouseBall(mTest->mPoint, 0, 3, FcWindow_getMouse_X(pWindow), FcWindow_getMouse_Y(pWindow), 10000);
	//FcGame_Ball2d_mouseBallBoost(&mTest->mPoint[0], 500, FcWindow_getMouse_X(pWindow), FcWindow_getMouse_Y(pWindow), pWindow->mWindow.mDeltaTime);
	FcGame_Ball2d_update(mTest->mBorder, mTest->mPoint, 3, pWindow->mWindow.mDeltaTime);

	FcGame_Mesh_draw_GL(&mTest->mMesh);

	FcNN_Train_Config_t mTrainConfig;

	mTestData[0] = abs(mData[1][0] - mData[2][0]);
	mTestData[1] = abs(mData[1][1] - mData[2][1]);

	mTrainConfig.mNumberEpoche = 10;
	mTrainConfig.mNumberTrain = 1;
	mTrainConfig.mLengthInput = 6;
	mTrainConfig.mLengthOutput = 2;
	mTrainConfig.mTrainData = (float*)mData;
	mTrainConfig.mTargetData = (float*)mTestData;

	FcNN_train(mTest->mNN, &mTrainConfig);

	return 0;
}

FCDEF FcError_t xBall_freeGL(FcWindow_t* pWindow, void* pTest) {
	FcError_t	mWindowError = FCWINDOW_ERROR_NOERROR;
	const FcPlatform_GL_t* pPlatform_GL;
	xBall_t* mTest = (xBall_t*)pTest;
	pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);
	FcGL_Program_free(pPlatform_GL, &mTest->mProgram);
	FcGame_Mesh_GL_free(pWindow, &mTest->mMesh);
	return mWindowError;
}

FCDEF FcError_t xBall_Menu_GameGL(FcWindow_t* pWindow, void* pTest) {
	size_t i;
	FcGame_Object_t mObject = { 0 };
	FcError_t	mWindowError;
	const FcPlatform_GL_t* pPlatform_GL;

	FcGL_Buffer_Array_setting_v3_t mSetting;

	xBall_t* mTest = (xBall_t*)pTest;

	pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);

	FcUI_Camera_setPosition(&mTest->mUI.mWindow, &mTest->mCamera, FcVec3f(0, 100, 0));

	FCLIBSSAFECALLF(mWindowError, FcUI_set_drawSceneGL(&mTest->mUI, xBall_drawGL, mTest));
gError:
	FcGame_Object_free(&mObject);
	//FcGame_Mesh_free(&mTest->mMesh);
	return mWindowError;
}

void FcXBall_ResizeWindow(unsigned width, unsigned height, void* pWindow, void* mData) {
	xBall_t* pTest = (xBall_t*)mData;

	pTest->mBorder.mHeightBorder0 = 20;
	pTest->mBorder.mHeightBorder1 = height - 20;
	pTest->mBorder.mWidthBorder0 = 20 + 50;
	pTest->mBorder.mWidthBorder1 = width - 20;
}

FcError_t xBall_Menu_Game(xBall_t* pTest) {
	FcError_t mError;
	FcUI_Graphics_Config_t mConfigSetting;
	FcUI_Object_Button_t mButton;
	FcUI_Object_t mUI_Objects;
	const _TCHAR* mText[] = {
		_T("Back"),
		_T("Score"),
	};
	size_t mID_MENU[] = {
		XBALL_MENU_BACK,
	};
	size_t mLength[] = {
		sizeof(_T("Back")),
		sizeof(_T("Score")),
	};

	mError = FCERROR_NOERROR;
	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = FcXBall_ResizeWindow;
	mConfigSetting.mData = pTest;

	memset(&mUI_Objects, 0, sizeof(mUI_Objects));
	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Objects));

	for (size_t i = 0; i < 2; i++) {
		mButton.mX = 35;
		mButton.mY = 40 + i * 60;
		mButton.mHeight = 40;
		mButton.mWidth = 50;
		mButton.mFontHeight = 16;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0xff335544;
		mButton.mSelectColor = 0x00116699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = xBall_ButtonFunc;
		mButton.mData = pTest;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
	}

	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pTest->mUI, &mUI_Objects, &mConfigSetting));

	FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pTest->mUI, xBall_Menu_GameGL, pTest));

gError:
	FcUI_Object_free(&mUI_Objects);
	return mError;
}

FcError_t xBall_Menu_Setting(xBall_t* pTest) {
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
		XBALL_MENU_BACK,
		XBALL_MENU_VSYNC,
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
		mButton.mFontHeight = 34;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0xff4499ff;
		mButton.mSelectColor = 0x00116699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = xBall_ButtonFunc;
		mButton.mData = pTest;
		FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
	}

	for (size_t i = 1; i < 2; i++) {
		mRadioButton.mX = 200;
		mRadioButton.mY = 50 + i * 50;
		mRadioButton.mHeight = 30;
		mRadioButton.mWidth = 90;
		mRadioButton.mFontHeight = 30;
		mRadioButton.mID = mID_MENU[i];
		mRadioButton.mDefaultColor = 0x55449911;
		mRadioButton.mSelectColor = 0x00116699;
		mRadioButton.mFontColor = 0xffffffff;
		memcpy(mRadioButton.mText, mText[i], mLength[i]);
		mRadioButton.mType = FCUI_OBJECT_RADIOBUTTON;
		mRadioButton.mCallback = xBall_ButtonFunc;
		mRadioButton.mData = pTest;
		mRadioButton.mStatus = FCUI_ACTIVITY_RADIOBUTTON_DISABLE;
		FCUISAFECALLF(mError, FcUI_Object_add_radioButton(&mUI_Objects, &mRadioButton));
	}

	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = NULL;
	mConfigSetting.mData = NULL;

	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pTest->mUI, &mUI_Objects, &mConfigSetting));
gError:
	FcUI_Object_free(&mUI_Objects);
	return mError;
}

FcError_t xBall_Menu(xBall_t* pTest) {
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
		XBALL_MENU_START,
		XBALL_MENU_SETTING,
		XBALL_MENU_EXIT
	};
	size_t mLength[] = {
		sizeof(_T("Start")),
		sizeof(_T("Setting")),
		sizeof(_T("Exit"))
	};
	memset(&mUI_Objects, 0, sizeof(mUI_Objects));

	FCLIBSSAFECALL(mError, (pTest), FCERROR_INVALID_ARGUMENT);

	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Objects));

	for (size_t i = 0; i < 3; i++) {
		mButton.mX = 100;
		mButton.mY = 150 - i * 50;
		mButton.mHeight = 34;
		mButton.mWidth = 100;
		mButton.mFontHeight = 34;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0x55449911;
		mButton.mSelectColor = 0x00116699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = xBall_ButtonFunc;
		mButton.mData = pTest;
		FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
	}

	mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mConfigSetting.pResizeWindow = NULL;
	mConfigSetting.mData = NULL;

	//FCLIBSSAFECALLF(mError, FcUI_initUI(&pTest->mUI, &mUI_Objects, &mConfigSetting));
	//FCLIBSSAFECALLF(mError, FcAudio_PlayAudioW_0(&pTest->mAudio, L"C:/Users/User/Downloads/1.wav"));
gError:
	FcUI_Object_free(&mUI_Objects);
	return mError;
}

FcError_t xBall_ButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2) {
	FcError_t mError = FCERROR_NOERROR;
	FcUI_t* mUI = (FcUI_t*)pUI;
	xBall_t* pTest = (xBall_t*)pData2;
	FcUI_Button_t* mButton;
	FcUI_TextView_t* mTextView;
	FcUI_RadioButton_t* mRadioButton;

	switch (type) {
	case FCUI_OBJECT_BUTTON:
		mButton = (FcUI_Button_t*)pData1;
		if (mButton->mID == XBALL_MENU_START) {
			FCLIBSSAFECALLF(mError, xBall_Menu_Game(pTest));
		}
		else if (mButton->mID == XBALL_MENU_SETTING) {
			FCLIBSSAFECALLF(mError, xBall_Menu_Setting(pTest));
		}
		else if (mButton->mID == XBALL_MENU_BACK) {
			FCLIBSSAFECALLF(mError, xBall_Menu(pTest));
		}
		else if (mButton->mID == XBALL_MENU_EXIT) {
			FCLIBSSAFECALLF(mError, xBall_free(pTest));
		}
		break;
	case FCUI_OBJECT_TEXTVIEW:
		mTextView = (FcUI_TextView_t*)pData1;
		break;
	case FCUI_OBJECT_RADIOBUTTON:
		mRadioButton = (FcUI_RadioButton_t*)pData1;
		if (mRadioButton->mID == XBALL_MENU_VSYNC) {
			if (pTest->mVSync == FCUI_ACTIVITY_RADIOBUTTON_ENABLE) {
				FCLIBSSAFECALLF(mError, FcUI_Window_vSync_Enable(mUI));
				pTest->mVSync = FCUI_ACTIVITY_RADIOBUTTON_DISABLE;
			}
			else {
				FCLIBSSAFECALLF(mError, FcUI_Window_vSync_Disable(mUI));
				pTest->mVSync = FCUI_ACTIVITY_RADIOBUTTON_ENABLE;
			}
		}
		break;
	}
gError:
	return mError;
}

FCDEF FcError_t xBall(FcPlatform_t* pPlatform) {
	const _TCHAR* mText[] = {
		_T("Start"),
		_T("Setting"),
		_T("Exit")
	};
	size_t mID_MENU[] = {
		XBALL_MENU_START,
		XBALL_MENU_SETTING,
		XBALL_MENU_EXIT
	};
	size_t mLength[] = {
		sizeof(_T("Start")),
		sizeof(_T("Setting")),
		sizeof(_T("Exit"))
	};
	FcUI_Setting_t mUI_Config;
	FcUI_Font_Config_t mFontConfig;
	FcUI_Object_Button_t mButton;
	FcUI_Object_RadioButton_t mRadioButton;
	xBall_t mBall = { 0 };
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pPlatform), FCERROR_INVALID_ARGUMENT);

	//memset(&mBall, 0, sizeof(mBall));

	mUI_Config.mWindowConfig.mY = 100;
	mUI_Config.mWindowConfig.mX = 100;
	mUI_Config.mWindowConfig.mWidth = 400;
	mUI_Config.mWindowConfig.mHeight = 800;
	mUI_Config.mWindowConfig.mVSync = false;
	mUI_Config.mWindowConfig.mFullscreen = false;
	mUI_Config.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
	mUI_Config.mGraphicsConfig.pResizeWindow = NULL;
	mUI_Config.mGraphicsConfig.mData = NULL;

	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Config.mObjects));

	mFontConfig.mType = FCUI_FONT_ATLAS_SDF;
	mFontConfig.mData.mBasic.mPixelHeight = 128;
	memcpy(mFontConfig.mDictionary, _T("BackvSyncScore"), sizeof(_T("BackvSyncScore")));
	memcpy(mFontConfig.mFontName, _T("C:\\Windows\\Fonts\\Inkfree.ttf"), sizeof(_T("C:\\Windows\\Fonts\\Inkfree.ttf")));

	FcUI_Object_add_font(&mUI_Config.mObjects, &mFontConfig);

	for (size_t i = 0; i < 3; i++) {
		mButton.mX = 100;
		mButton.mY = 150 - i * 50;
		mButton.mHeight = 34;
		mButton.mWidth = 100;
		mButton.mFontHeight = 34;
		mButton.mID = mID_MENU[i];
		mButton.mDefaultColor = 0x55449911;
		mButton.mSelectColor = 0xffaa6699;
		mButton.mTextColor = 0xffffffff;
		memcpy(mButton.mText, mText[i], mLength[i]);
		mButton.mType = FCUI_OBJECT_BUTTON;
		mButton.mCallback = xBall_ButtonFunc;
		mButton.mData = &mBall;
		FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Config.mObjects, &mButton));
	}


	FcNN_Config_t mConfig;
	FcNN_Config(&mConfig, 0.001, 6, 1);
	FcNN_Config_pushConnected(&mConfig, 6, NN_LOGISTIC);
	FcNN_Config_pushConnected(&mConfig, 24, NN_LOGISTIC);
	FcNN_Config_pushConnected(&mConfig, 48, NN_LOGISTIC);
	FcNN_Config_pushConnected(&mConfig, 2, NN_LOGISTIC);

	FCLIBSSAFECALLF(mError, FcNN(&mBall.mNN, &mConfig));

	FCLIBSSAFECALLF(mError, FcAudio(&mBall.mAudio));

	FCLIBSSAFECALLF(mError, FcUI(&mBall.mUI, pPlatform, &mUI_Config));
	FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mBall.mUI, xBall_initGL, &mBall));

	FCLIBSSAFECALLF(mError, FcUI_dispatch(&mBall.mUI));
	//FCLIBSSAFECALLF(mError, xBall_free(&mBall));

gError:
	FcUI_Object_free(&mUI_Config.mObjects);
	return mError;
}

FCDEF FcError_t xBall_free(xBall_t* pBall) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pBall), FCERROR_INVALID_ARGUMENT);

	FCLIBSSAFECALLF(mError, FcAudio_Shutdown(&pBall->mAudio));

	FCLIBSSAFECALLF(mError, FcNN_free(&pBall->mNN));

	FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pBall->mUI, xBall_freeGL, pBall));
	//FCLIBSSAFECALLF(mError, FcUI_free(&pBall->mUI));

gError:
	return mError;
}

#endif //_XBALL_H_