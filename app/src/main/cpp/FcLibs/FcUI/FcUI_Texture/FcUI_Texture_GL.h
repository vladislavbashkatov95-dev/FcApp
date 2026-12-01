#ifndef _FCUI_TEXTURE_GL_H_
#define _FCUI_TEXTURE_GL_H_

#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Window.h"

typedef struct _FcUI_Texture_2D_GL_copy_t{
    GLuint mWidth;
    GLuint mHeight;
    void*  mData;
}FcUI_Texture_2D_GL_copy_t;

typedef struct _FcUI_Texture_2D_GL_t{
    GLuint                      mWidth;
    GLuint                      mHeight;
    FcUI_Window_t              *mWindow;
    FcGL_Texture_2D_t           mTexture;
    //FcGL_Texture_2D_t          *mTextureGraph;
    FcUI_Texture_2D_GL_copy_t   mData;

} FcUI_Texture_2D_GL_t;

FCUIDEF FcError_t FcUI_Texture_2D_GL(FcUI_Texture_2D_GL_t* pTexture, FcUI_Window_t* pWindow, GLuint width, GLuint height);
FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F(FcUI_Texture_2D_GL_t* pTexture, FcUI_Window_t* pWindow, GLuint width, GLuint height);
FCUIDEF FcError_t FcUI_Texture_2D_GL_copy(FcUI_Texture_2D_GL_t* pTexture, FcUI_Texture_2D_GL_copy_t* pData);
FCUIDEF FcError_t FcUI_Texture_2D_GL_free(FcUI_Texture_2D_GL_t* pTexture);

FCUIDEF FcError_t FcUI_Texture_2D_GL_queue(FcWindow_t* pWindow, void* pTexture);
FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F_queue(FcWindow_t* pWindow, void* pTexture);
FCUIDEF FcError_t FcUI_Texture_2D_GL_copy_queue(FcWindow_t* pWindow, void* pTexture);
FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F_copy_queue(FcWindow_t* pWindow, void* pTexture);
FCUIDEF FcError_t FcUI_Texture_2D_GL_free_queue(FcWindow_t* pWindow, void* pTexture);


FCUIDEF FcError_t FcUI_Texture_2D_GL(FcUI_Texture_2D_GL_t* pTexture, FcUI_Window_t* pWindow, GLuint width, GLuint height){
    FcError_t mError;
    FCUISAFECALL(mError, (pTexture && pWindow), FCUI_ERROR_PARAMETERS);
    pTexture->mWidth = width;
    pTexture->mHeight = height;
    pTexture->mWindow = pWindow;
    FCUISAFECALLF(mError, FcUI_Window_GraphicsQueue_push_GL(pWindow, FcUI_Texture_2D_GL_queue, pTexture));
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F(FcUI_Texture_2D_GL_t* pTexture, FcUI_Window_t* pWindow, GLuint width, GLuint height) {
    FcError_t mError;
    FCUISAFECALL(mError, (pTexture && pWindow), FCUI_ERROR_PARAMETERS);
    pTexture->mWidth = width;
    pTexture->mHeight = height;
    pTexture->mWindow = pWindow;
    FCUISAFECALLF(mError, FcUI_Window_GraphicsQueue_push_GL(pWindow, FcUI_Texture_2D_GL_R_F_queue, pTexture));
gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_copy(FcUI_Texture_2D_GL_t* pTexture, FcUI_Texture_2D_GL_copy_t* pData){
    FcError_t mError;
    FCUISAFECALL(mError, (pTexture && pData), FCUI_ERROR_PARAMETERS);
    pTexture->mData = *pData;
    FCUISAFECALLF(mError, FcUI_Window_GraphicsQueue_push_GL(pTexture->mWindow, FcUI_Texture_2D_GL_copy_queue, pTexture));
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F_copy(FcUI_Texture_2D_GL_t* pTexture, FcUI_Texture_2D_GL_copy_t* pData) {
    FcError_t mError;
    FCUISAFECALL(mError, (pTexture && pData), FCUI_ERROR_PARAMETERS);
    pTexture->mData = *pData;
    FCUISAFECALLF(mError, FcUI_Window_GraphicsQueue_push_GL(pTexture->mWindow, FcUI_Texture_2D_GL_R_F_copy_queue, pTexture));
gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_free(FcUI_Texture_2D_GL_t* pTexture){
    FcError_t mError;
    FCUISAFECALL(mError, (pTexture), FCUI_ERROR_PARAMETERS);
    FCUISAFECALLF(mError, FcUI_Window_GraphicsQueue_push_GL(pTexture->mWindow, FcUI_Texture_2D_GL_free_queue, pTexture));
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F_queue(FcWindow_t* pWindow, void* pTexture) {
    FcUI_Texture_2D_GL_t* mTexture;
    FcGL_Texture_2D_Config_t mConfig;
    FcGL_Texture_2D_Config_t mConfigGraph;
    const FcPlatform_GL_t* mPlatform;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCUISAFECALL(mError, (pWindow && pTexture), FCUI_ERROR_PARAMETERS);
    mTexture = (FcUI_Texture_2D_GL_t*)pTexture;

    mConfig.mWidth = mTexture->mWidth;
    mConfig.mHeight = mTexture->mHeight;
    mConfig.mFilter = FcGL_Texture_Filter_NEAREST;
    mConfig.mFormat = FcGL_Texture_Format_R;
    mConfig.mWrap = FcGL_Texture_WRAP_EDGE;
    mConfig.mData = NULL;

    mPlatform = FcWindow_getPlatform_GL(pWindow);
    FCUISAFECALLF(mError, FcGL_Texture_2D_float(mPlatform, &mTexture->mTexture, &mConfig));
gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_queue(FcWindow_t* pWindow, void* pTexture){
    FcUI_Texture_2D_GL_t* mTexture;
    FcGL_Texture_2D_Config_t mConfig;
    const FcPlatform_GL_t* mPlatform;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCUISAFECALL(mError, (pWindow && pTexture), FCUI_ERROR_PARAMETERS);
    mTexture = (FcUI_Texture_2D_GL_t*)pTexture;

    mConfig.mWidth = mTexture->mWidth;
    mConfig.mHeight = mTexture->mHeight;
    mConfig.mFilter = FcGL_Texture_Filter_LINEAR;
    mConfig.mFormat = FcGL_Texture_Format_RGBA;
    mConfig.mWrap = FcGL_Texture_WRAP_EDGE;
    mConfig.mData = NULL;

    mPlatform = FcWindow_getPlatform_GL(pWindow);
    FCUISAFECALLF(mError, FcGL_Texture_2D(mPlatform, &mTexture->mTexture, &mConfig));
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_copy_queue(FcWindow_t* pWindow, void* pTexture){
    const FcPlatform_GL_t* mPlatform;
    FcUI_Texture_2D_GL_t* mTexture;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCUISAFECALL(mError, (pWindow && pTexture), FCUI_ERROR_PARAMETERS);
    mTexture = (FcUI_Texture_2D_GL_t*)pTexture;
    mPlatform = FcWindow_getPlatform_GL(pWindow);
    FCUISAFECALLF(mError, FcGL_Texture_2D_RGBA_copy(mPlatform, &mTexture->mTexture, mTexture->mData.mData, mTexture->mData.mWidth, mTexture->mData.mHeight));
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_R_F_copy_queue(FcWindow_t* pWindow, void* pTexture) {
    const FcPlatform_GL_t* mPlatform;
    FcUI_Texture_2D_GL_t* mTexture;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCUISAFECALL(mError, (pWindow && pTexture), FCUI_ERROR_PARAMETERS);
    mTexture = (FcUI_Texture_2D_GL_t*)pTexture;
    mPlatform = FcWindow_getPlatform_GL(pWindow);
    FCUISAFECALLF(mError, FcGL_Texture_2D_R_F_copy(mPlatform, &mTexture->mTexture, mTexture->mData.mData, mTexture->mData.mWidth, mTexture->mData.mHeight));
gError:
    return mError;
}

FCUIDEF FcError_t FcUI_Texture_2D_GL_free_queue(FcWindow_t* pWindow, void* pTexture){
    FcUI_Texture_2D_GL_t* mTexture;
    const FcPlatform_GL_t* mPlatform;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCUISAFECALL(mError, (pWindow && pTexture), FCUI_ERROR_PARAMETERS);
    mTexture = (FcUI_Texture_2D_GL_t*)pTexture;
    mPlatform = FcWindow_getPlatform_GL(pWindow);
    FCUISAFECALLF(mError, FcGL_Texture_2D_free(mPlatform, &mTexture->mTexture));
    memset(&mTexture->mTexture, 0, sizeof(mTexture->mTexture));
    gError:
    return mError; 
}

#endif //_FCUI_TEXTURE_GL_H_