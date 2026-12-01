#ifndef _FCUI_CONFIG_GRAPHICS_GL_0_H_
#define _FCUI_CONFIG_GRAPHICS_GL_0_H_


#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Window.h"
#include "FcUI/FcUI_Buffer.h"
#include "FcUI/FcUI_Object.h"
#include "FcUI/FcUI_Texture.h"
#include "FcMath.h"

typedef struct _FcUI_Config_Graphics_GL_0_t {
    size_t                      mTextureGraphCount;
    FcUI_Texture_2D_GL_t*       mTextureGraph;
    FcUI_Texture_2D_GL_t        mTexture;
    FcUI_Program_t              mProgram;
    FcUI_Buffer_Array_v3_GL_t   mBuffer0;

    FcMatrix4x4f_t              mMVP_GL0;
    GLint                       uMVP;
    GLint                       uTime;
    GLint                       uColor;
    GLint                       uMouse;
    GLint                       uIsPressed;
    void                        (*pResizeWindow)(unsigned width, unsigned height, void* pWindow, void* mData);
    void                        *mResizeData;
}FcUI_Config_Graphics_GL_0_t;


FCUIDEF void FcUI_Render_GL_0_resizeWindow(unsigned width, unsigned height, void* pWindow, void* pGraphics);

FCUIDEF FcError_t FcUI_Config_Graphics_GL_0(FcUI_Config_Graphics_GL_0_t* pGraphics, FcUI_Graphics_Config_t* pConfig, FcUI_Window_t* pWindow, FcUI_Font_t* pFont, FcUI_Object_t* pObject);
FCUIDEF FcError_t FcUI_Config_Graphics_GL_0_free(FcUI_Config_Graphics_GL_0_t* pGraphics);
FCUIDEF FcError_t FcUI_Config_Graphics_updateTexture_GL_0(FcUI_Config_Graphics_GL_0_t* pGraphics, FcUI_Window_t* pWindow, FcUI_Font_t* pFont);
FCUIDEF FcError_t FcUI_Config_Graphics_GL_0_queue(FcWindow_t* pWindow, void* pProgram);

FCUIDEF FcError_t FcUI_Config_Graphics_GL_0(FcUI_Config_Graphics_GL_0_t* pGraphics, FcUI_Graphics_Config_t* pConfig, FcUI_Window_t* pWindow, FcUI_Font_t* pFont, FcUI_Object_t* pObject){
    size_t                          mWidth, mHeight, i, j, numberGraph;
    FcImage_FcFont_RGBA_t*          mImage;
    FcUI_Graph_t*                   mGraph;
    FcUI_Texture_2D_GL_copy_t       mCopy;
    FcUI_Font_Config_t              mFontSetting;
    FcUI_Buffer_v2_GL_config_t      mBufferConfig;
    float                           mMin, mMax, mDist;
    FcError_t                       mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pGraphics && pWindow), FCUI_ERROR_PARAMETERS);

    mImage = NULL;
    mWidth = FcUI_Window_getWidth(pWindow);
    mHeight = FcUI_Window_getHeight(pWindow);

    FCUISAFECALLF(mError, FcUI_Program(&pGraphics->mProgram, pWindow, FCUI_PROGRAM_GL_GRAPHICS_0));

    FCUISAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(FcUI_Window_getWindow(pWindow), FcUI_Config_Graphics_GL_0_queue, pGraphics));

    numberGraph = FcUI_Object_get_graph_number(pObject);

    pGraphics->mTextureGraph = (FcUI_Texture_2D_GL_t*)calloc(numberGraph, sizeof(FcUI_Texture_2D_GL_t));

    for (i = 0; i < numberGraph; i++) {
        mGraph = FcUI_Object_get_graph(pObject, i);
        mCopy.mData = mGraph->mGraphData;
        mCopy.mHeight = 1;
        mCopy.mWidth = mGraph->mGraphLength;
        switch (mGraph->mGraphType) {
            case FCUI_TYPE_GRAPH_FLOAT:
                mMin = FLT_MAX;
                mMax = FLT_MIN;
                for (j = 0; j < mGraph->mGraphLength; j++)
                    mMin = min(((float*)mGraph->mGraphData)[j], mMin),
                    mMax = max(((float*)mGraph->mGraphData)[j], mMax);
                mDist = mMax - mMin;
                for (j = 0; j < mGraph->mGraphLength; j++) {
                    ((float*)mGraph->mGraphData)[j] = (((float*)mGraph->mGraphData)[j] - mMin) / mDist;
                }
                FCUISAFECALLF(mError, FcUI_Texture_2D_GL_R_F(&pGraphics->mTextureGraph[i], pWindow, mGraph->mGraphLength, 1));
                FCUISAFECALLF(mError, FcUI_Texture_2D_GL_R_F_copy(&pGraphics->mTextureGraph[i], &mCopy));
                pGraphics->mTextureGraphCount++;
                break;
            case FCUI_TYPE_GRAPH_INTEGER:
            case FCUI_TYPE_GRAPH_SHORT:
        }
    }

    mImage = FcUI_Font_getAtlas_Image(pFont);
    if (mImage) {
        mWidth = mImage->mWidth;
        mHeight = mImage->mHeight;
    }

    FCUISAFECALLF(mError, FcUI_Texture_2D_GL(&pGraphics->mTexture, pWindow, mWidth, mHeight));

    if (mImage) {
        mCopy.mData = mImage->mData;
        mCopy.mHeight = mImage->mHeight;
        mCopy.mWidth = mImage->mWidth;
        FCUISAFECALLF(mError, FcUI_Texture_2D_GL_copy(&pGraphics->mTexture, &mCopy));
    }
    pGraphics->mMVP_GL0 = FcMatrix4x4f_glOrtho(0, FcUI_Window_getClientWidth(pWindow), 0, FcUI_Window_getClientHeight(pWindow), 0, 1);

    pGraphics->mResizeData      = pConfig->mData;
    pGraphics->pResizeWindow    = pConfig->pResizeWindow;
gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Config_Graphics_GL_0_queue(FcWindow_t* pWindow, void* pProgram) {
    FcError_t		mError;
    FcUI_Config_Graphics_GL_0_t* mProgram;
    FcGL_Program_t* mProgram_GL;
    GLint mUniformNumber, i;
    GLsizei mLength;
    GLint mSize;
    GLenum mType;
    const FcPlatform_GL_t* pPlatform_GL;
    FCUISAFECALL(mError, (pWindow && pProgram), FCUI_ERROR_PARAMETERS);
    mError = FCUI_ERROR_NOERROR;
    mProgram = (FcUI_Config_Graphics_GL_0_t*)pProgram;
    pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
    mProgram_GL = FcUI_Program_getProgram_GL(&mProgram->mProgram);
    mProgram->uMVP = FcGL_Program_getUniformLocation(pPlatform_GL, mProgram_GL, "uMVP");
    mProgram->uTime = FcGL_Program_getUniformLocation(pPlatform_GL, mProgram_GL, "uTime");
    mProgram->uColor = FcGL_Program_getUniformLocation(pPlatform_GL, mProgram_GL, "uColor");
    mProgram->uMouse = FcGL_Program_getUniformLocation(pPlatform_GL, mProgram_GL, "uMouse");
    mProgram->uIsPressed = FcGL_Program_getUniformLocation(pPlatform_GL, mProgram_GL, "uIsPressed");
    
    //glEnable(GL_ALPHA_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    //glGetProgramiv(mProgram_GL->mID, GL_ACTIVE_UNIFORMS, &mUniformNumber);
    //for (i = 0; i < mUniformNumber; i++)
    //{
    //    glGetActiveUniform(mProgram_GL->mID, i, sizeof(mUniformName), &mLength, &mSize, &mType, mUniformName);
    //    printf("Program Uniform: %s \n", mUniformName);
    //}

gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Config_Graphics_GL_0_free(FcUI_Config_Graphics_GL_0_t* pGraphics) {
    size_t i;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pGraphics), FCUI_ERROR_PARAMETERS);

    //FCUISAFECALLF(mError, FcUI_View_Basic_free(&pBasic->mView));

    //FCUISAFECALLF(mError, FcUI_Buffer_v2_GL_free(&pBasic->mBuffer0));
    for (i = 0; i < pGraphics->mTextureGraphCount; i++) {
        FCUISAFECALLF(mError, FcUI_Texture_2D_GL_free(&pGraphics->mTextureGraph[i]));
    }
    FCUISAFECALLF(mError, FcUI_Texture_2D_GL_free(&pGraphics->mTexture));
    FCUISAFECALLF(mError, FcUI_Program_free(&pGraphics->mProgram));
    pGraphics->mResizeData = NULL;
    pGraphics->pResizeWindow = NULL;
    pGraphics->mMVP_GL0 = FcMatrix4x4f_identity();
    pGraphics->uMVP = 0;
    pGraphics->uTime = 0;
    pGraphics->uColor = 0;
    pGraphics->uMouse = 0;
    pGraphics->uIsPressed = 0;
    free(pGraphics->mTextureGraph);
gError:
    return mError;
}


#endif //_FCUI_Config_GRAPHICS_GL_0_H_
