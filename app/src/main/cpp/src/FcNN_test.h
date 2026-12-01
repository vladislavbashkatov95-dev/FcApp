#ifndef _FCNN_TEST_H_
#define _FCNN_TEST_H_


#include "FcLibs.h"



const char* mFcTest_NN_Pixel_vertex = GLSL(
        precision mediump float;
        precision mediump int;
    in vec2 aPosition;
    in vec2 aTexCoord;
    uniform mat4 uMVP;
    uniform vec2 uMouse;
    out mat4 fView;
    out vec2 fMouse;
    out vec2 fTexCoord;
    void main(){
        fMouse = uMouse;
        fTexCoord = aTexCoord;
        gl_Position = vec4(aPosition, 0, 1);
    }
);

const char* mFcTest_NN_Pixel_fragment = GLSL(
        precision mediump float;
        precision mediump int;
    in vec2 fTexCoord;
    in vec2 fMouse;
    out vec4 FragColor;
    uniform sampler2D sTexture;
    void main(){
        FragColor = texture(sTexture, fTexCoord).rgba;
    }
);

typedef struct _FcNN_test_t {
    FcUI_t          mUI;
    FcNN_t*         mNN;

    size_t  mOffsetPoints;
    float   mPoints[200][2];
    float   mTypePoint[200][2];

    FcUI_Buffer_v2_GL_t mBuffer;
    FcGL_Program_t      mProgram;
    FcGL_Texture_2D_t   mTexture;
}FcNN_test_t;

void FcNN_test_updateImage(FcWindow_t* pWindow, FcNN_test_t* pTest) {
    FcNN_Train_Config_t mTrainConfig;
    const FcPlatform_GL_t* mPlatform;
    ptrdiff_t mWidth = FcWindow_getClientWidth(pWindow) / 4;
    ptrdiff_t mHeight = FcWindow_getClientHeight(pWindow) / 4 ;
    mPlatform = FcWindow_getPlatform_GL(pWindow);
    uint8_t* mImage = (uint8_t*)malloc(mHeight * mWidth * 4);

//#pragma omp parallel for schedule(static)
    for (ptrdiff_t i = 0; i < mHeight * mWidth; i+=1) {
        ptrdiff_t y = i / mWidth;
        ptrdiff_t x = i % mWidth;
        float mInput[2];
        float* mOutput;
            mInput[0] = ((float) x / mWidth  - 0.5);
            mInput[1] = ((float) y / mHeight - 0.5);
            mOutput = FcNN_forward(pTest->mNN, mInput, 2);

            mImage[((y) * mWidth + (x )) * 4 + 0] = mOutput[0] - mOutput[1];
            mImage[((y) * mWidth + (x )) * 4 + 1] = 255 * mOutput[0];
            mImage[((y) * mWidth + (x )) * 4 + 2] = 255 * mOutput[1];
            mImage[((y) * mWidth + (x )) * 4 + 3] = 255;

            
        
    }

    for (ptrdiff_t i = 0; i < pTest->mOffsetPoints; i++) {
        ptrdiff_t _x = (pTest->mPoints[i][0] + 0.5) * mWidth;
        ptrdiff_t _y = (pTest->mPoints[i][1] + 0.5) * mHeight;
        ptrdiff_t y_min = (_y >= 5) ? _y - 5 : 0;
        ptrdiff_t y_max = (_y + 5 < mHeight) ? _y + 5 : mHeight - 1;
        ptrdiff_t x_min = (_x >= 5) ? _x - 5 : 0;
        ptrdiff_t x_max = (_x + 5 < mWidth)  ? _x + 5 : mWidth - 1;
        for (ptrdiff_t y = y_min; y <= y_max; ++y) {
            for (ptrdiff_t x = x_min; x <= x_max; ++x) {
                ptrdiff_t idx = (y * mWidth + x) * 4;

                if (pTest->mTypePoint[i][0]) {
                    mImage[idx + 0] = 127;
                    mImage[idx + 1] = 192;
                    mImage[idx + 2] = 63;
                    mImage[idx + 3] = 255;
                }
                if (pTest->mTypePoint[i][1]) {
                    mImage[idx + 0] = 255;
                    mImage[idx + 1] = 127;
                    mImage[idx + 2] = 192;
                    mImage[idx + 3] = 63;
                }
            }
        }
    }

    mTrainConfig.mNumberTrain = pTest->mOffsetPoints;
    mTrainConfig.mLengthInput = 2;
    mTrainConfig.mLengthOutput = 2;
    mTrainConfig.mTrainData = (float*)pTest->mPoints;
    mTrainConfig.mTargetData = (float*)pTest->mTypePoint;
    mTrainConfig.mNumberEpoche = 10;

    FcNN_train(pTest->mNN, &mTrainConfig);

    FcGL_Texture_2D_RGBA_copy(mPlatform, &pTest->mTexture, mImage, mWidth, mHeight);
    free(mImage);
}

size_t FcNN_testInitGL(FcWindow_t* pWindow, void* data) {
    size_t mWidth, mHeight;
    const FcPlatform_GL_t* pPlatform_GL;
    FcError_t mError;
    FcNN_Config_t mConfig;
    FcGL_Texture_2D_Config_t mTextureConfig;
    FcUI_Buffer_v2_GL_config_t mBufferConfig;
    float mVertex[16];
    int mIndex[6];
    FcNN_test_t* mTest =(FcNN_test_t*)data;
    //mTrainConfig.mNumberTrain = 200;
    //mTrainConfig.mLengthVector = 2;
    //mTrainConfig.mTrainData = &mXY[0][0];
    //mTrainConfig.mTargetData = &mTest[0][0];

    FcNN_Config(&mConfig, 0.1, 2, 1);
    FcNN_Config_pushConnected(&mConfig, 2, NN_LOGISTIC);
    FcNN_Config_pushConnected(&mConfig, 8, NN_LOGISTIC);
    FcNN_Config_pushConnected(&mConfig, 16, NN_LOGISTIC);
    FcNN_Config_pushConnected(&mConfig, 2, NN_LOGISTIC);

    //mTrainConfig.mLengthVector = 0;
    //mTrainConfig.mNumberEpoche = 0;
    //mTrainConfig.mNumberTrain = 0;

    FCUISAFECALLF(mError, FcNN(&mTest->mNN, &mConfig));
    //FcNN_print(mTest->mNN);

    pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    FCUISAFECALLF(mError, FcGL_Program(pPlatform_GL, mFcTest_NN_Pixel_vertex, NULL, NULL, mFcTest_NN_Pixel_fragment, NULL, &mTest->mProgram));

    mBufferConfig.mWindow = pWindow;
    mBufferConfig.mNameAttrib[0] = "aPosition";
    mBufferConfig.mNameAttrib[1] = "aTexCoord";
    mBufferConfig.mProgram = &mTest->mProgram;
    mBufferConfig.mData = mVertex;
    mBufferConfig.mIndex = mIndex;
    mBufferConfig.mDataSize = 16 * sizeof(float);
    mBufferConfig.mIndexSize = 6 * sizeof(int);
    mBufferConfig.mAttribVectorLength[0] = 2;
    mBufferConfig.mAttribVectorLength[1] = 2;


    _FcUI_RectangleGL_v2f(&mVertex, &mIndex, 0, 0, 2, 2);
    FcUI_Buffer_v2_GL(&mTest->mBuffer, &mBufferConfig);

    mWidth = FcWindow_getClientWidth(pWindow);
    mHeight = FcWindow_getClientHeight(pWindow);

    mTextureConfig.mWidth = mWidth;
    mTextureConfig.mHeight = mHeight;
    mTextureConfig.mFilter = FcGL_Texture_Filter_LINEAR;
    mTextureConfig.mFormat = FcGL_Texture_Format_RGBA;
    mTextureConfig.mWrap = FcGL_Texture_WRAP_EDGE;
    mTextureConfig.mData = NULL;

    FcGL_Texture_2D(pPlatform_GL, &mTest->mTexture, &mTextureConfig); 
    
    mWidth = FcWindow_getClientWidth(pWindow);
    mHeight = FcWindow_getClientHeight(pWindow);
    //uint8_t* mImage = (uint8_t*)calloc(1, mHeight * mWidth * 4 * sizeof(uint8_t));
    ////for (size_t y = 0; y < mHeight; y++) {
    ////    for (size_t x = 0; x < mWidth; x++)
    ////        for (size_t i = 0; i < 4; i++)
    ////        {
    ////            mImage[(y * mWidth + x) * 4 + i] = 0;
    ////        }
    ////}
    //FcGL_Texture_2D_copy(mPlatform, &mTest->mTexture, mImage, mWidth, mHeight);
    //free(mImage);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
gError:
    FcNN_Config_free(&mConfig);
    return mError;
}

size_t FcNN_freeGL(FcWindow_t* pWindow, void* data) {
    FcError_t mError = FCERROR_NOERROR;
    FcNN_test_t* mTest =(FcNN_test_t*)data;
    const FcPlatform_GL_t* mPlatform;
    mPlatform = FcWindow_getPlatform_GL(pWindow);

    FcGL_Program_free(mPlatform, &mTest->mProgram);
    FCUISAFECALLF(mError, FcGL_Texture_2D_free(mPlatform, &mTest->mTexture)); 
    FCUISAFECALLF(mError, FcUI_Buffer_v2_GL_free(&mTest->mBuffer));
    FCUISAFECALLF(mError, FcNN_free(&mTest->mNN));
    
gError:
    return mError;
}

size_t FcNN_testDrawGL(FcWindow_t* pWindow, void* data) {
    FcNN_test_t* mTest = (FcNN_test_t*)data;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    FcNN_test_updateImage(pWindow, mTest);
    
    FcGL_Program_bind(pPlatform_GL, &mTest->mProgram);
    FcUI_Buffer_v2_GL_bind_queue(pWindow, &mTest->mBuffer);
    FcGL_Texture_2D_bind(FcWindow_getPlatform_GL(pWindow), &mTest->mTexture);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    return 0;
}

size_t FcNN_testInput(FcUI_Input_data_t* pInput, void* pUI) {
    FcError_t mError = FCERROR_NOERROR;

    FcUI_t* mUI = (FcUI_t*)pUI;

    FcNN_test_t* mTest = (FcNN_test_t*)mUI->mInput.mData;

    float mWidth = FcUI_Window_getClientWidth(&mUI->mWindow);
    float mHeight = FcUI_Window_getClientHeight(&mUI->mWindow);



    switch (pInput->mType) {
        case FCUI_INPUT_DEVICE_TOUCH:
        case FCUI_INPUT_DEVICE_MOUSE:
            if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Left_PRESS ||
                    pInput->mEvent.mTouch.touchKeyCode == FCWINDOW_TOUCH_TAP_PRESS) {
                mTest->mPoints[mTest->mOffsetPoints][0] = pInput->mEvent.mMouse.x / mWidth - 0.5;
                mTest->mPoints[mTest->mOffsetPoints][1] = pInput->mEvent.mMouse.y / mHeight - 0.5;
                if (mTest->mOffsetPoints % 2 == 0)
                    mTest->mTypePoint[mTest->mOffsetPoints][0] = 1;
                else
                    mTest->mTypePoint[mTest->mOffsetPoints][1] = 1;
                mTest->mOffsetPoints += mTest->mOffsetPoints < 199 ? 1 : 0;
            }
            break;
        case FCUI_INPUT_DEVICE_KEYBOARD:
            if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {

                break;
            }
        case FCUI_INPUT_WINDOW_EVENT:
            if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_CREATE) {

                FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, FcNN_testInitGL, mTest));
                FcUI_GraphicsQueue_sync(&mTest->mUI);
                FCUISAFECALLF(mError, FcUI_set_drawSceneGL(&mTest->mUI, FcNN_testDrawGL, mTest));
                break;
            }
            else if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_DESTROY) {
                FCUISAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&mTest->mUI, FcNN_freeGL, mTest));
            }
    }
    
gError:
    return mError;
}

static FcError_t FcTest_NN_Input(FCUI_OBJECT type, void* data, void* object, void* pNN){
    FcUI_Button_t   *mButton;
    FcError_t mError = FCERROR_NOERROR;
    FcNN_test_t* mTest = (FcNN_test_t*)pNN;
    switch (type) { 
        case FCUI_OBJECT_BUTTON:
		mButton = (FcUI_Button_t*)object;
        if (mButton->mID == 1){
            break;
        }
        break;
    }

gError:
    return mError;
}

FcError_t FcTest_NN(FcPlatform_t* pPlatform) {
	FcUI_Setting_t mUI_Config;
	FcUI_Font_Config_t mFontConfig;
	//FcUI_Object_TextView_t mTextView;
	//FcUI_Object_Button_t mButton;

    FcNN_test_t mTest = { 0 };
    FcError_t mError = FCERROR_NOERROR;
    memset(&mFontConfig, 0, sizeof(mFontConfig));
    mUI_Config.mWindowConfig.mY = 100;
    mUI_Config.mWindowConfig.mX = 100;
    mUI_Config.mWindowConfig.mWidth = 1024;
    mUI_Config.mWindowConfig.mHeight = 800;
    mUI_Config.mWindowConfig.mVSync = 1;
    mUI_Config.mWindowConfig.mFullscreen = false;
    mUI_Config.mWindowConfig.mFunction = FcNN_testInput;
    mUI_Config.mWindowConfig.mData = &mTest;

    mUI_Config.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    mUI_Config.mGraphicsConfig.pResizeWindow = NULL;
    mUI_Config.mGraphicsConfig.mData = NULL;

    FcUI_Object_Button_t btn;
    btn.mID = 1, btn.mType = FCUI_OBJECT_BUTTON,
        btn.mX = 100, btn.mY = 80,
        btn.mWidth = 150, btn.mHeight = 75,
        btn.mFontHeight = 50, btn.mDefaultColor = FC_TO_ARGB(FcCyanA400),
        btn.mSelectColor = FC_TO_ARGB(FcBlueGrey900),
        btn.mTextColor = FC_TO_ARGB(FcBlueGreyA400),
        btn.mCallback = FcTest_NN_Input, btn.mData = &mTest;
    memcpy(btn.mText, TEXT("test"), sizeof(TEXT("test")));

	FCLIBSSAFECALLF(mError, FcUI_Object(&mUI_Config.mObjects));
    FCLIBSSAFECALLF(mError, FcUI_Object_add_button(&mUI_Config.mObjects, &btn));



	mFontConfig.mType = FCUI_FONT_ATLAS_SDF;
	mFontConfig.mData.mBasic.mPixelHeight = 128;
	memcpy(mFontConfig.mFontName, _T("Arial (TrueType)"), sizeof(_T("Arial (TrueType)")));

	FcUI_Object_add_font(&mUI_Config.mObjects, &mFontConfig);


    FCUISAFECALLF(mError, FcUI(&mTest.mUI, pPlatform, &mUI_Config));
    FCUISAFECALLF(mError, FcUI_dispatch(&mTest.mUI));

	//}
    gError:
	FcUI_Object_free(&mUI_Config.mObjects);
    return mError;
}



#endif //_FCNN_TEST_H_