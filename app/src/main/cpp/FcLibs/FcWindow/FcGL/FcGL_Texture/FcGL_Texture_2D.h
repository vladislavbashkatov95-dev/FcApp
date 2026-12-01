#ifndef __FCGL_TEXTURE_2D_H__
#define __FCGL_TEXTURE_2D_H__

#include "FcWindow/FcPlatform/FcPlatform_GL.h"
#include "FcWindow/FcError.h"
#include "FcGL_Texture.h"

typedef struct _FcGL_Texture_2D_t{
    GLuint mTexture_ID;
}FcGL_Texture_2D_t;

typedef struct _FcGL_Texture_2D_Config_t{
    FcGL_Texture_Wrap_e         mWrap;
    FcGL_Texture_Filter_e       mFilter;
    FcGL_Texture_Format_e       mFormat;
    GLuint                      mWidth;
    GLuint                      mHeight;
    const void*                 mData;
}FcGL_Texture_2D_Config_t;


FCDEF FcError_t FcGL_Texture_2D(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, FcGL_Texture_2D_Config_t* pOptions);
FCDEF FcError_t FcGL_Texture_2D_float(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, FcGL_Texture_2D_Config_t* pOptions);
FCDEF FcError_t FcGL_Texture_2D_bind(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture);
FCDEF FcError_t FcGL_Texture_2D_RGBA_copy(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, const void* mImage, GLuint width, GLuint height);
FCDEF FcError_t FcGL_Texture_2D_R_F_copy(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, const void* mImage, GLuint width, GLuint height);
FCDEF FcError_t FcGL_Texture_2D_free(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture);

FCDEF FcError_t FcGL_Texture_2D(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, FcGL_Texture_2D_Config_t* pOptions){
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (!pPlatform_GL ||
        !pTexture ||
        !pOptions){
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pPlatform_GL_NULL;
        if (!pTexture) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pTexture_NULL;
        if (!pOptions) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pOptions_NULL;
        goto gError;
    }
    glGenTextures(1, &pTexture->mTexture_ID);
    glBindTexture(GL_TEXTURE_2D, pTexture->mTexture_ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, pOptions->mFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, pOptions->mFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, pOptions->mWrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, pOptions->mWrap);
    glTexImage2D(GL_TEXTURE_2D, 0, pOptions->mFormat, pOptions->mWidth, pOptions->mHeight, 0, pOptions->mFormat, GL_UNSIGNED_BYTE, pOptions->mData);
    gError:
    return mError;
}

FCDEF FcError_t FcGL_Texture_2D_float(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, FcGL_Texture_2D_Config_t* pOptions) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (!pPlatform_GL ||
        !pTexture ||
        !pOptions) {
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pPlatform_GL_NULL;
        if (!pTexture) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pTexture_NULL;
        if (!pOptions) mError = FCWINDOW_ERROR_GL_FcGL_Texture_pOptions_NULL;
        goto gError;
    }
    glGenTextures(1, &pTexture->mTexture_ID);
    glBindTexture(GL_TEXTURE_2D, pTexture->mTexture_ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, pOptions->mFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, pOptions->mFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, pOptions->mWrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, pOptions->mWrap);
    glTexImage2D(GL_TEXTURE_2D, 0, pOptions->mFormat, pOptions->mWidth, pOptions->mHeight, 0, pOptions->mFormat, GL_FLOAT, pOptions->mData);
gError:
    return mError;
}

FCDEF FcError_t FcGL_Texture_2D_bind(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture){
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (!pPlatform_GL ||
        !pTexture){
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_bind_pPlatform_GL_NULL;
        if (!pTexture) mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_bind_pTexture_NULL;
        goto gError;
    }
    glBindTexture(GL_TEXTURE_2D, pTexture->mTexture_ID);
    gError:
    return mError;
}

FCDEF FcError_t FcGL_Texture_2D_RGBA_copy(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, const void* pImage, GLuint width, GLuint height)
{
    FcGL_Texture_2D_Config_t mOptions;
    GLint mWidth = 0, mHeight = 0;
    GLint mCurrentFormat = GL_RGBA; 
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    
    if (!pPlatform_GL || !pTexture || !pImage) {
        if (!pImage)       mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pImage_NULL;
        if (!pTexture)     mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pTexture_NULL;
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pPlatform_GL_NULL;
        goto gError;
    }
    
    glBindTexture(GL_TEXTURE_2D, pTexture->mTexture_ID);

#ifdef GL_TEXTURE_WIDTH
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &mWidth);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &mHeight);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &mCurrentFormat);

    if (width != (GLuint)mWidth || height != (GLuint)mHeight) {
        GLint mWrapS = GL_CLAMP_TO_EDGE;
        GLint mFilterMin = GL_LINEAR;

        glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &mWrapS);
        glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &mFilterMin);

        mOptions.mWrap   = (FcGL_Texture_Wrap_e)mWrapS;
        mOptions.mFilter = (FcGL_Texture_Filter_e)mFilterMin;
        mOptions.mFormat = (FcGL_Texture_Format_e)mCurrentFormat;
        mOptions.mWidth  = width;
        mOptions.mHeight = height;
        mOptions.mData   = pImage;

        glDeleteTextures(1, &pTexture->mTexture_ID);
        pTexture->mTexture_ID = 0;

        mError = FcGL_Texture_2D(pPlatform_GL, pTexture, &mOptions);
        if (mError) goto gError;
    }
    else
#endif
    {
        glTexSubImage2D(
            GL_TEXTURE_2D, 
            0, 0, 0, 
            (GLsizei)width, 
            (GLsizei)height, 
            (GLenum)mCurrentFormat, 
            GL_UNSIGNED_BYTE,
            pImage
        );
    }

gError:
    return mError;
}

FCDEF FcError_t FcGL_Texture_2D_R_F_copy(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture, const void* pImage, GLuint width, GLuint height){
    FcGL_Texture_2D_Config_t mOptions;
    GLint mWidth = 0, mHeight = 0;
    GLint mCurrentFormat = GL_RED;
    FcError_t mError = FCWINDOW_ERROR_NOERROR;

    if (!pPlatform_GL || !pTexture || !pImage) {
        if (!pImage)       mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pImage_NULL;
        if (!pTexture)     mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pTexture_NULL;
        if (!pPlatform_GL) mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_copy_pPlatform_GL_NULL;
        goto gError;
    }

    glBindTexture(GL_TEXTURE_2D, pTexture->mTexture_ID);

#ifdef GL_TEXTURE_WIDTH
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &mWidth);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &mHeight);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_INTERNAL_FORMAT, &mCurrentFormat);

    if (width != (GLuint)mWidth || height != (GLuint)mHeight) {
        GLint mWrapS = GL_CLAMP_TO_EDGE;
        GLint mFilterMin = GL_LINEAR;

        glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, &mWrapS);
        glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &mFilterMin);

        mOptions.mWrap      = (FcGL_Texture_Wrap_e)mWrapS;
        mOptions.mFilter    = (FcGL_Texture_Filter_e)mFilterMin;
        mOptions.mFormat    = (FcGL_Texture_Format_e)mCurrentFormat;
        mOptions.mWidth     = width;
        mOptions.mHeight    = height;
        mOptions.mData      = pImage;

        glDeleteTextures(1, &pTexture->mTexture_ID);
        pTexture->mTexture_ID = 0;
        
        mError = FcGL_Texture_2D_float(pPlatform_GL, pTexture, &mOptions);
        if (mError) goto gError;
    }
    else
#endif
    {
        glTexSubImage2D(
            GL_TEXTURE_2D,
            0, 0, 0,
            (GLsizei)width,
            (GLsizei)height,
            (GLenum)mCurrentFormat,
            GL_FLOAT,
            pImage
        );
    }

gError:
    return mError;
}


FCDEF FcError_t FcGL_Texture_2D_free(const FcPlatform_GL_t* pPlatform_GL, FcGL_Texture_2D_t* pTexture) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    if (!pPlatform_GL) {
        mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_free_pPlatform_GL_NULL;
        goto gError;
    }
    if (!pTexture) {
        mError = FCWINDOW_ERROR_GL_FcGL_Texture_2D_free_pTexture_NULL;
        goto gError;
    }
    if (pTexture->mTexture_ID != 0) {
        glDeleteTextures(1, &pTexture->mTexture_ID);
        pTexture->mTexture_ID = 0;
    }

gError:
    return mError;
}


#endif //__FCGL_TEXTURE_2D_H__
