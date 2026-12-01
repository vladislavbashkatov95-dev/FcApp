#ifndef __FLAPPY_BIRD_H__
#define __FLAPPY_BIRD_H__

#include "FcLibs.h"

typedef enum _FlappyBird_e {
    FLAPPY_BIRD_MENU_START = 1,
    FLAPPY_BIRD_MENU_SETTING = 2,
    FLAPPY_BIRD_MENU_EXIT = 4,
    FLAPPY_BIRD_MENU_BACK,
    FLAPPY_BIRD_MENU_VSYNC
}FlappyBird_e;

const char* FlappyBird_vertex = GLSL(
in vec3 aPosition;
in vec2 aTexCoord;
in vec3 aNormCoord;

uniform mat4 mMVP;
uniform mat4 ModelViewMatrix;
uniform vec3 mCameraPosition;
uniform vec2 iResolution;

out vec2 fTexCoord;
out vec3 fNorm;
out vec3 fLightPosition;
out vec3 fPosition;

void main() {


    fLightPosition = mCameraPosition;
    fPosition = vec3(ModelViewMatrix * vec4(aPosition, 1.0));

    fNorm = normalize(aNormCoord);
    fTexCoord = aTexCoord;
    gl_Position = mMVP * vec4(aPosition, 1);
}
);

const char* FlappyBird_fragment = GLSL(
out vec4 FragColor;

in vec2 fTexCoord;
in vec3 fNorm;
in vec3 fLightPosition;
in vec3 fPosition;
in vec2 iResolution;

uniform sampler2D mTexture;

vec3 ads(vec3 mPosition, vec3 norm){
    vec3 n = normalize(norm);

    vec3 s = normalize(vec3(fLightPosition - mPosition));

    vec3 v = normalize(-mPosition);

    vec3 r = reflect(-s, n);

    return vec3(max(dot(s, n), 0.0)) + pow(max(dot(r, v), 0.0),  32);
}

void main() {
    FragColor =  texture(mTexture, fTexCoord);

    FragColor =  vec4(0.1) + vec4(ads(fPosition, fNorm), 1.0);
});


typedef struct _Flappy_Bird_Hero_t {
    GLfloat mX;
    GLfloat mY;
    GLfloat mVelocity;
    GLfloat mAngle;
    GLfloat mWidth;
    GLfloat mHeight;
    GLuint  mTextureID;
    GLuint  mBufferLength;
    FcGL_Buffer_Array_v3_t mBufferHeroGL;
} Flappy_Bird_Hero_t;

typedef struct Flappy_Bird_Pipe_t {
    GLfloat mX;
    GLfloat mY;
    GLfloat mWidth;
    GLfloat mHeight;
    GLfloat mOffset;
} Flappy_Bird_Pipe_t;

typedef struct _Flappy_Bird_t {
	FcUI_t              mUI;
    FcGame_Program_t      mProgram;
    Flappy_Bird_Hero_t  mHero;
    FcUI_Camera_t       mCamera;
    GLint               mMVP_ID;
    GLint               mModelViewMatrix;
    GLint               mCamera_ID;

    FcUI_Activity_RadioButton_GL0_t mVsync;
    FcGame_Mesh_t*          mTerrain;

    FcGame_Skybox_t         mSkybox;
    FcGame_Water_t          mWater;

    GLuint                  mBufferPlaneGL_Length[2];
    FcGL_Buffer_Array_v3_t  mBufferPlaneGL[2];
}Flappy_Bird_t;

FCDEF FcError_t Flappy_Bird(FcPlatform_t* pPlatform);

FCDEF FcError_t Flappy_Bird_free(Flappy_Bird_t* pFlappyBird);
FcError_t FlappyBird_ButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2);

//void CreateBox(uint32_t color, float posX, float posY, float width, float height)
//{
//    float normalizedPosX = (2.0f * posX / WindowSizeX) - 1.0f;
//    float normalizedPosY = 1.0f - (2.0f * posY / WindowSizeY);
//    float normalizedWidth = 2.0f * width / WindowSizeX;
//    float normalizedHeight = 2.0f * height / WindowSizeY;
//
//    float vertices[] = {
//        normalizedPosX,                 normalizedPosY,
//        normalizedPosX + normalizedWidth, normalizedPosY,
//        normalizedPosX,                 normalizedPosY - normalizedHeight,
//        normalizedPosX + normalizedWidth, normalizedPosY - normalizedHeight
//    };
//
//    glUseProgram(colorProgram);
//
//    glVertexAttribPointer(gPositionHandle, 2, GL_FLOAT, GL_FALSE, 0, vertices);
//    glEnableVertexAttribArray(gPositionHandle);
//
//    float r = ((color >> 16) & 0xFF) / 255.0f;
//    float g = ((color >> 8) & 0xFF) / 255.0f;
//    float b = (color & 0xFF) / 255.0f;
//    float a = ((color >> 24) & 0xFF) / 255.0f;
//
//    glUniform4f(gColorHandle, r, g, b, a);
//
//    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
//}

FCDEF FcError_t FlappyBird_initGL(FcWindow_t* pWindow, void* pFlappyBird) {
    FcError_t	mWindowError;
    const FcPlatform_GL_t* pPlatform_GL;
    FcGL_Texture_2D_Config_t mConfig;
    FcGL_Buffer_Array_setting_v2_t mSetting;
    Flappy_Bird_t* mTest = (Flappy_Bird_t*)pFlappyBird;

    pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);
    FCLIBSSAFECALLF(mWindowError, FcGame_Program(pPlatform_GL, &mTest->mProgram, FlappyBird_vertex, NULL, NULL, FlappyBird_fragment, NULL));



gError:
    return mWindowError;
}

size_t FlappyBird_drawGL(FcWindow_t* pWindow, void* data) {
    size_t i;
    Flappy_Bird_t* mTest = (Flappy_Bird_t*)data;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    FcGame_Program_bind(&mTest->mProgram);

    //FcGL_Texture_2D_bind(pPlatform_GL, &mTest->mTexture);

    FcGame_Program_setMVP(&mTest->mProgram, &mTest->mCamera);

    //FcGL_Buffer_Array_bind_v3(pPlatform_GL, &mTest->mHero.mBufferHeroGL);

    //glDrawArrays(GL_TRIANGLES, 0, mTest->mHero.mBufferLength);

    
    for (i = 0; i < 2; i++)
    {
        FcGL_Buffer_Array_bind_v3(pPlatform_GL, &mTest->mBufferPlaneGL[i]);

        glDrawArrays(GL_TRIANGLES, 0, mTest->mBufferPlaneGL_Length[i]);
    }
    FcGame_Program_draw(&mTest->mProgram, mTest->mTerrain);

    FcGame_Skybox_draw(&mTest->mSkybox, &mTest->mCamera, 10.0f);
    FcGame_Water_draw(&mTest->mWater, &mTest->mCamera);
    return 0;
}

FCDEF FcError_t FlappyBird_freeGL(FcWindow_t* pWindow, void* pFlappyBird) {

    FcError_t	mWindowError = FCWINDOW_ERROR_NOERROR;
    const FcPlatform_GL_t* pPlatform_GL;
    Flappy_Bird_t* mTest = (Flappy_Bird_t*)pFlappyBird;
    pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);
    FcGame_Program_free(&mTest->mProgram);
    FcGL_Buffer_Array_bind_v3(pPlatform_GL, &mTest->mHero.mBufferHeroGL);
    FcGame_Skybox_free(&mTest->mSkybox);
    FcGame_Water_free(&mTest->mWater);
    return mWindowError;
}

FcError_t FlappyBird_Input(FcUI_Input_data_t* pInput, void* pFlappyBird) {
    int i;
    Flappy_Bird_t* mTest = (Flappy_Bird_t*)pFlappyBird;

    ptrdiff_t							mWidth, mHeight;

    mWidth = FcUI_Window_getClientWidth(&mTest->mUI.mWindow);
    mHeight = FcUI_Window_getClientHeight(&mTest->mUI.mWindow);

    switch (pInput->mType) {
    case FCUI_INPUT_DEVICE_MOUSE:
        FcUI_Camera_ProcessMouseMovement(&mTest->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
        switch (pInput->mEvent.mMouse.mouseKeyCode) {
        case FCWINDOW_MOUSE_Left_PRESS:


            break;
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


FCDEF FcError_t FlappyBird_Menu_GameGL(FcWindow_t* pWindow, void* pFlappyBird) {
    size_t i;
    FcVec8f_t mTerrain[36];
    FcVec3f_t mPosition[2] = { FcVec3f(0,200,0), FcVec3f(0, 100, 0) };
    FcGame_Object_t mObject = { 0 };
    FcError_t	mWindowError;
    const FcPlatform_GL_t* pPlatform_GL;

   
    FcGL_Buffer_Array_setting_v3_t mSetting;

    Flappy_Bird_t* mTest = (Flappy_Bird_t*)pFlappyBird;

    pPlatform_GL = FcUI_Window_getPlatform_GL(&mTest->mUI.mWindow);

    mTest->mCamera = FcUI_Camera(&mTest->mUI.mWindow);

   // mTest->mMVP_ID = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "mMVP");


    FCLIBSSAFECALLF(mWindowError, FcGame_Object_read(&mObject, _T("C:\\Users\\User\\Downloads\\3.obj")));


    mSetting.mArrayData = mObject.mVertexData;
    mSetting.mSizeArray = mObject.mVertexLength * sizeof(FcVec8f_t);
    mSetting.mVertexAttrib[0] = "aPosition";
    mSetting.mVertexAttrib[1] = "aTexCoord";
    mSetting.mVertexAttrib[2] = "aNormCoord";
    mSetting.mVertexOffset[0] = 0 * sizeof(GLfloat);
    mSetting.mVertexOffset[1] = 3 * sizeof(GLfloat);
    mSetting.mVertexOffset[2] = 5 * sizeof(GLfloat);
    mSetting.mVertexStride[0] = 8 * sizeof(GLfloat);
    mSetting.mVertexStride[1] = 8 * sizeof(GLfloat);
    mSetting.mVertexStride[2] = 8 * sizeof(GLfloat);
    mSetting.mVertexVectorLength[0] = 3;
    mSetting.mVertexVectorLength[1] = 2;
    mSetting.mVertexVectorLength[2] = 3;
    FcGL_Buffer_Array_v3(pPlatform_GL, &mTest->mProgram.mProgram, &mTest->mHero.mBufferHeroGL, &mSetting);
    mTest->mHero.mBufferLength = mObject.mVertexLength;

    for (i = 0; i < 2; i++) {

        FcUI_Cube8_obj(&mTerrain, mPosition[i], 1 + i * 10, 1, 1 + i * 10);

        mSetting.mArrayData = mTerrain->m;
        mSetting.mSizeArray = sizeof(mTerrain);
        mSetting.mVertexAttrib[0] = "aPosition";
        mSetting.mVertexAttrib[1] = "aTexCoord";
        mSetting.mVertexAttrib[2] = "aNormCoord";
        mSetting.mVertexOffset[0] = 0 * sizeof(GLfloat);
        mSetting.mVertexOffset[1] = 3 * sizeof(GLfloat);
        mSetting.mVertexOffset[2] = 5 * sizeof(GLfloat);
        mSetting.mVertexStride[0] = 8 * sizeof(GLfloat);
        mSetting.mVertexStride[1] = 8 * sizeof(GLfloat);
        mSetting.mVertexStride[2] = 8 * sizeof(GLfloat);
        mSetting.mVertexVectorLength[0] = 3;
        mSetting.mVertexVectorLength[1] = 2;
        mSetting.mVertexVectorLength[2] = 3;
        FcGL_Buffer_Array_v3(pPlatform_GL, &mTest->mProgram.mProgram, &mTest->mBufferPlaneGL[i], &mSetting);
        mTest->mBufferPlaneGL_Length[i] = sizeof(mTerrain) / sizeof(*mTerrain);
    }

    FCLIBSSAFECALLF(mWindowError, FcGame_Skybox(pWindow, &mTest->mSkybox));
    FCLIBSSAFECALLF(mWindowError, FcGame_Water(pPlatform_GL, &mTest->mWater));
    FcGame_Mesh_plane(&mTest->mTerrain, 500, 500, 1, 1);
    FcGame_Mesh_GL(pPlatform_GL, &mTest->mProgram.mProgram, &mTest->mTerrain);

   // glPointSize(2);
    glEnable(GL_DEPTH_TEST);
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    //glEnable(GL_CULL_FACE); // Enable face culling
    //glCullFace(GL_BACK);
    //glFrontFace(GL_CCW);
    //FcUI_Cube(&mCube, 0.2);

    //mBufferConfig.mWindow = FcUI_Window_getWindow(&mTest->mUI.mWindow);
    //mBufferConfig.mNameAttrib[0] = "aPosition";
    //mBufferConfig.mAttribVectorLength[0] = 2;
    //mBufferConfig.mProgram = &mTest->mProgram;
    //mBufferConfig.mData = (float*)mCube;
    //mBufferConfig.mDataSize = sizeof(mCube);
    //FCUISAFECALLF(mWindowError, FcUI_Buffer_Array_v1_GL(&mTest->mBufferCube, &mBufferConfig));

    //mTest->mColorID = FcGL_Program_getUniformLocation(pPlatform_GL, &mTest->mProgram, "uObjectColor");

    FCLIBSSAFECALLF(mWindowError, FcUI_set_drawSceneGL(&mTest->mUI, FlappyBird_drawGL, mTest));
gError:
    FcGame_Object_free(&mObject);
    //FcGame_Mesh_free(&mTest->mMesh);
    return mWindowError;
}

FcError_t FlappyBird_Menu_Game(Flappy_Bird_t* pBird) {

    FcError_t mError;
    FcUI_Graphics_Config_t mConfigSetting;
    mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    mConfigSetting.pResizeWindow = NULL;
    mConfigSetting.mData = NULL;
    //FCLIBSSAFECALLF(mError, FcUI_initUI(&pBird->mUI, NULL, &mConfigSetting));

    FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pBird->mUI, FlappyBird_Menu_GameGL, pBird));



gError:
    return mError;
}


FcError_t FlappyBird_Menu_Setting(Flappy_Bird_t* pBird) {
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
        FLAPPY_BIRD_MENU_BACK,
        FLAPPY_BIRD_MENU_VSYNC,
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
        mButton.mDefaultColor = 0xff4499ff;
        mButton.mSelectColor = 0x00116699;
        mButton.mTextColor = 0xffffffff;
        memcpy(mButton.mText, mText[i], mLength[i]);
        mButton.mType = FCUI_OBJECT_BUTTON;
        mButton.mCallback = FlappyBird_ButtonFunc;
        mButton.mData = pBird;
        FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
    }

    for (size_t i = 1; i < 2; i++) {
        mRadioButton.mX = 200;
        mRadioButton.mY = 50 + i * 50;
        mRadioButton.mHeight = 30;
        mRadioButton.mWidth = 90;
        mRadioButton.mFontHeight = 16;
        mRadioButton.mID = mID_MENU[i];
        mRadioButton.mDefaultColor = 0x55449911;
        mRadioButton.mSelectColor = 0x00116699;
        mRadioButton.mFontColor = 0xffffffff;
        memcpy(mRadioButton.mText, mText[i], mLength[i]);
        mRadioButton.mType = FCUI_OBJECT_RADIOBUTTON;
        mRadioButton.mCallback = FlappyBird_ButtonFunc;
        mRadioButton.mData = pBird;
        mRadioButton.mStatus = pBird->mVsync;
        FCUISAFECALLF(mError, FcUI_Object_add_radioButton(&mUI_Objects, &mRadioButton));
    }

    mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    mConfigSetting.pResizeWindow = NULL;
    mConfigSetting.mData = NULL;

    //FCLIBSSAFECALLF(mError, FcUI_initUI(&pBird->mUI, &mUI_Objects, &mConfigSetting));
gError:
    FcUI_Object_free(&mUI_Objects);
    return mError;
}

FcError_t FlappyBird_Menu(Flappy_Bird_t* pBird) {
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
        FLAPPY_BIRD_MENU_START,
        FLAPPY_BIRD_MENU_SETTING,
        FLAPPY_BIRD_MENU_EXIT
    };
    size_t mLength[] = {
        sizeof(_T("Start")),
        sizeof(_T("Setting")),
        sizeof(_T("Exit"))
    };
    memset(&mUI_Objects, 0, sizeof(mUI_Objects));

    FCLIBSSAFECALL(mError, (pBird), FCERROR_INVALID_ARGUMENT);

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
        mButton.mCallback = FlappyBird_ButtonFunc;
        mButton.mData = pBird;
        FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Objects, &mButton));
    }

    mConfigSetting.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    mConfigSetting.pResizeWindow = NULL;
    mConfigSetting.mData = NULL;

   // FCLIBSSAFECALLF(mError, FcUI_initUI(&pBird->mUI, &mUI_Objects, &mConfigSetting));
gError:
    FcUI_Object_free(&mUI_Objects);
    return mError;
}

FcError_t FlappyBird_ButtonFunc(FCUI_OBJECT type, void* pUI, void* pData1, void* pData2) {
    FcError_t mError = FCERROR_NOERROR;
    FcUI_t* mUI = (FcUI_t*)pUI;
    Flappy_Bird_t* pBird = (Flappy_Bird_t*)pData2;
    FcUI_Button_t* mButton;
    FcUI_TextView_t* mTextView;
    FcUI_RadioButton_t* mRadioButton;


    switch (type) {
    case FCUI_OBJECT_BUTTON:
        mButton = (FcUI_Button_t*)pData1;
        if (mButton->mID == FLAPPY_BIRD_MENU_START) {
            FlappyBird_Menu_Game(pBird);
        }
        else if (mButton->mID == FLAPPY_BIRD_MENU_SETTING) {
           FlappyBird_Menu_Setting(pBird);
        }
        else if (mButton->mID == FLAPPY_BIRD_MENU_BACK) {
           FlappyBird_Menu(pBird);
        }
        else if (mButton->mID == FLAPPY_BIRD_MENU_EXIT) {
           Flappy_Bird_free(pBird);
        }
        break;
    case FCUI_OBJECT_TEXTVIEW:
        mTextView = (FcUI_TextView_t*)pData1;
        break;
    case FCUI_OBJECT_RADIOBUTTON:
        mRadioButton = (FcUI_RadioButton_t*)pData1;
        if (mRadioButton->mID == FLAPPY_BIRD_MENU_VSYNC) {
            if (pBird->mVsync == FCUI_ACTIVITY_RADIOBUTTON_ENABLE) {
                FcUI_Window_vSync_Enable(mUI);
                pBird->mVsync = FCUI_ACTIVITY_RADIOBUTTON_DISABLE;
            }
            else {
                FcUI_Window_vSync_Disable(mUI);
                pBird->mVsync = FCUI_ACTIVITY_RADIOBUTTON_ENABLE;
            }
        }
        break;
    }
    return mError;
}

FCDEF FcError_t Flappy_Bird(FcPlatform_t* pPlatform) {
    const _TCHAR* mText[] = {
        _T("Start"),
        _T("Setting"),
        _T("Exit")
    };
    size_t mID_MENU[] = {
        FLAPPY_BIRD_MENU_START,
        FLAPPY_BIRD_MENU_SETTING,
        FLAPPY_BIRD_MENU_EXIT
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
    Flappy_Bird_t mBird = { 0 };
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pPlatform), FCERROR_INVALID_ARGUMENT);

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
        mButton.mCallback = FlappyBird_ButtonFunc;
        mButton.mData = &mBird;
        FCUISAFECALLF(mError, FcUI_Object_add_button(&mUI_Config.mObjects, &mButton));
    }
    



    FCLIBSSAFECALLF(mError, FcUI(&mBird.mUI, pPlatform, &mUI_Config));
    FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mBird.mUI, FlappyBird_initGL, &mBird));
    //FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&mBird.mUI, FlappyBird_drawGL, &mBird));
    FCLIBSSAFECALLF(mError, FcUI_dispatch(&mBird.mUI));
    FCLIBSSAFECALLF(mError, Flappy_Bird_free(&mBird));


gError:
    FcUI_Object_free(&mUI_Config.mObjects);
	return mError;
}

FCDEF FcError_t Flappy_Bird_free(Flappy_Bird_t* pFlappyBird) {
    FcError_t mError = FCERROR_NOERROR;
    FCLIBSSAFECALL(mError, (pFlappyBird), FCERROR_INVALID_ARGUMENT);
    
    FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&pFlappyBird->mUI, FlappyBird_freeGL, pFlappyBird));

gError:
    return mError;
}

#endif //__FLAPPY_BIRD_H__