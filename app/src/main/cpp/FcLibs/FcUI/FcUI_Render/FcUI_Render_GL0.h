#ifndef _FCUI_RENDER_GL0_H_
#define _FCUI_RENDER_GL0_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Font.h"
#include "FcUI/FcUI_Texture.h"
#include "FcUI/FcUI_Window.h"
#include "FcUI/FcUI_View.h"
//#include "FcUI_Render.h"

typedef struct _FcUI_Render_SelectUI_t {
	float mColor[4];
	GLuint mStartIndex;
	GLuint mCount;
}FcUI_Render_SelectUI_t;


FCUIDEF FcError_t FcUI_Render_GL_0_resizeWindow_GL(FcWindow_t* pWindow, void* pGraphics) {
	const FcPlatform_GL_t* pPlatform_GL;
	FcError_t		mError;
	mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pWindow && pGraphics), FCWINDOW_ERROR_PARAMETER_0);

	pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
	glViewport(0, 0, FcWindow_getClientWidth(pWindow), FcWindow_getClientHeight(pWindow));

gError:
	return mError;
}

FCUIDEF void FcUI_Render_GL_0_resizeWindow(unsigned width, unsigned height, void* pWindow, void* pGraphics) {
	FcWindow_t* mWindow;
	FcUI_Config_Graphics_GL_0_t* mGraphics;
	mWindow = (FcWindow_t*)pWindow;
	mGraphics = (FcUI_Config_Graphics_GL_0_t*)pGraphics;

	mGraphics->mMVP_GL0 = FcMatrix4x4f_glOrtho(0, width, 0, height, 0, 1);
	FcWindow_GraphicsQueue_push_GL(mWindow, FcUI_Render_GL_0_resizeWindow_GL, pGraphics);

	if (mGraphics->pResizeWindow)
		mGraphics->pResizeWindow(width, height, pWindow, mGraphics->mResizeData);
}

FCUIDEF void FcUI_Render_SelectUI(FcUI_View_Field_t* pField, ptrdiff_t mMouseX, ptrdiff_t mMouseY, FcUI_Render_SelectUI_t* pIndex) {
    FcUI_View_Info_t* pInfo;

    pIndex->mCount = 0;
    pIndex->mStartIndex = 0;

    if (!pField || !pIndex || !pField->mField) return;

    if (mMouseX >= 0 && (size_t)mMouseX < pField->mWidth &&
        mMouseY >= 0 && (size_t)mMouseY < pField->mHeight) {


        pInfo = pField->mField[(size_t)mMouseY * pField->mWidth + (size_t)mMouseX];

        if (pInfo) {
            pIndex->mColor[0] = pInfo->mSelectColor[0];
            pIndex->mColor[1] = pInfo->mSelectColor[1];
            pIndex->mColor[2] = pInfo->mSelectColor[2];
            pIndex->mColor[3] = pInfo->mSelectColor[3];

            pIndex->mStartIndex = pInfo->mStart_ID * 6;
            pIndex->mCount = (pInfo->mEnd_ID - pInfo->mStart_ID) * 6;
        }
    }
}

FCUIDEF FcError_t FcUI_Render_GL_0(FcWindow_t* pWindow, void* pRender) {
    size_t i, mMouseState;
    float mColor[4];
    GLuint mStartingIndices;
    FcUI_Render_SelectUI_t mIndex;
    GLuint mEndIndices;
    GLuint mCount;
    FcError_t mError;
    FcUI_Render_t* mRender;
    const FcPlatform_GL_t* pPlatform_GL;
    FcGL_Program_t* mProgram;
    size_t mMouseXY[2], mWidth, mHeight;
    bool isSelected;
    GLint samplerArrayLoc;
    GLint samplers[2];

    FCUISAFECALL(mError, (pWindow && pRender), FCWINDOW_ERROR_PARAMETER_0);
    mError = FCWINDOW_ERROR_NOERROR;
    pPlatform_GL = NULL;
    samplers[0] = 0;
    samplers[1] = 1;
    mRender = (FcUI_Render_t*)pRender;
    pWindow->mWindow.mClock = clock();

    pPlatform_GL = FcUI_Window_getPlatform_GL(mRender->mWindow);
    if (!pPlatform_GL) goto gError;

    mProgram = FcUI_Program_getProgram_GL(FcUI_Config_getProgram(mRender->mConfig));
    samplerArrayLoc = glGetUniformLocation(mProgram->mID, "sTexture");

    mMouseXY[0] = FcWindow_getMouse_X(pWindow);
    mMouseXY[1] = FcWindow_getMouse_Y(pWindow);
    mHeight = FcWindow_getHeight(pWindow);
    mWidth = FcWindow_getWidth(pWindow);
    if (mWidth == 0) mWidth = 1;
    if (mHeight == 0) mHeight = 1;



    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    FcUI_Render_GL0_draw(&mRender->mRenderGL0, pWindow);

    glDepthMask(GL_FALSE);

    FcGL_Program_bind(pPlatform_GL, mProgram);
    FcGL_Program_Uniform_bind_m4(pPlatform_GL, mProgram, mRender->mConfig->mData.mGraphics_0.uMVP, &mRender->mConfig->mData.mGraphics_0.mMVP_GL0.ml);
    FcGL_Program_Uniform_bind_f1(pPlatform_GL, mProgram, mRender->mConfig->mData.mGraphics_0.uTime, (float)pWindow->mWindow.mClock / CLOCKS_PER_SEC);
    FcGL_Program_Uniform_bind_f2(pPlatform_GL, mProgram, mRender->mConfig->mData.mGraphics_0.uMouse, (float)mMouseXY[0] / mWidth, (float)mMouseXY[1] / mHeight);

    FcUI_Buffer_Array_v3_GL_bind_queue(pWindow, &mRender->mConfig->mData.mGraphics_0.mBuffer0);

    FcUI_Render_SelectUI(mRender->mViewField, mMouseXY[0], mMouseXY[1], &mIndex);

    //glUniform1i(glGetUniformLocation(shaderProgram, "image"), 0);

    for (i = 0; i < mRender->mView->mData.mGraphics_GL_0.mNumberObjects; i++) {
        if (mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mTexture) {
            glActiveTexture(GL_TEXTURE0);
            FcGL_Texture_2D_bind(pPlatform_GL, mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mTexture);
        }
        if (mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mTextureGraph) {
            glActiveTexture(GL_TEXTURE1);
            FcGL_Texture_2D_bind(pPlatform_GL, mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mTextureGraph);
        }
        
        glUniform1iv(samplerArrayLoc, 2, samplers);

        mStartingIndices    = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mStart_ID * 6;
        mEndIndices         = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mEnd_ID * 6;
        mCount              = mEndIndices - mStartingIndices;

        isSelected = (mIndex.mStartIndex == mStartingIndices && mIndex.mCount == mCount);

        if (isSelected) {
            mColor[0] = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mSelectColor[0];
            mColor[1] = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mSelectColor[1];
            mColor[2] = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mSelectColor[2];
            mColor[3] = mRender->mView->mData.mGraphics_GL_0.mDrawElement2Info[i].mSelectColor[3];
        }
        else {
            mColor[0] = 1.0f;
            mColor[1] = 1.0f;
            mColor[2] = 1.0f;
            mColor[3] = 0.0f;
        }

        FcGL_Program_Uniform_bind_f4(pPlatform_GL, mProgram, mRender->mConfig->mData.mGraphics_0.uColor, mColor[0], mColor[1], mColor[2], mColor[3]);

        glDrawArrays(GL_TRIANGLES, mStartingIndices, mCount);
    }

    glDepthMask(GL_TRUE);

    glSwapBuffers(pWindow);

    pWindow->mWindow.mDeltaTime = FcWindowGL_getDeltaTime(&pWindow->mWindow);
    pWindow->mWindow.mFPS = 1.0 / (pWindow->mWindow.mDeltaTime);

    return mError;
gError:
    printf("FcUI_Render_GL_0 Error Code: %zd\n", mError);
    return mError;
}

#endif //_FCUI_RENDER_GL0_H_