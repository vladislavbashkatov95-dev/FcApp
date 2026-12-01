#ifndef _FCUI_RENDER_GL0_CONFIG_H_
#define _FCUI_RENDER_GL0_CONFIG_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Font.h"
#include "FcUI/FcUI_Texture.h"
#include "FcUI/FcUI_Window.h"
#include "FcUI/FcUI_View.h"
#include "FcUI/FcUI_View_Field.h"
#include "FcUI/FcUI_Raster.h"

typedef struct _FcUI_Render_GL0_t {
	//FcUI_Object_t*			mObjects;
	FcUI_Config_t*			mType;
	FcUI_View_t*			mView;
	FcUI_View_Field_t*		mViewField;
	FcUI_Window_t*			mWindow;
	FcUI_Raster_t			mRaster;
}FcUI_Render_GL0_t;



FCUIDEF FcError_t FcUI_Render_GL0(FcUI_Render_GL0_t* pRender, FcUI_Raster_Config_t* pConfig);
FCUIDEF FcError_t FcUI_Render_GL0_draw(FcUI_Render_GL0_t* pRender, FcWindow_t* pWindow);
FCUIDEF FcError_t FcUI_Render_GL0_free(FcUI_Render_GL0_t* pRender);

FCUIDEF FcError_t FcUI_Render_GL0(FcUI_Render_GL0_t* pRender, FcUI_Raster_Config_t* pConfig) {
	FcUI_Buffer_Array_v3_GL_config_t mBufferConfig;
	FcError_t mError;
	FCUISAFECALL(mError, (pRender && pConfig), FCUI_ERROR_PARAMETERS);
	//FCUISAFECALL(mError, (pConfig->mObjects), FCUI_ERROR_FcUI_Render_GL0_mObjects_NULL);
	FCUISAFECALL(mError, (pConfig->mView), FCUI_ERROR_FcUI_Render_GL0_mView_NULL);
	FCUISAFECALL(mError, (pConfig->mWindow), FCUI_ERROR_FcUI_Render_GL0_mWindow_NULL);
	mError = FCUI_ERROR_NOERROR;

	pRender->mView = pConfig->mView;
	pRender->mViewField = pConfig->mViewField;
	pRender->mWindow = pConfig->mWindow;
	pRender->mType = pConfig->mType;

	mBufferConfig.mWindow = FcUI_Window_getWindow(pConfig->mWindow);
	mBufferConfig.mNameAttrib[0] = "aPosition";
	mBufferConfig.mNameAttrib[1] = "aColor";
	mBufferConfig.mNameAttrib[2] = "aTexCoord";
	mBufferConfig.mAttribVectorLength[0] = 4;
	mBufferConfig.mAttribVectorLength[1] = 4;
	mBufferConfig.mAttribVectorLength[2] = 4;
	mBufferConfig.mProgram = FcUI_Program_getProgram_GL(&pRender->mType->mData.mGraphics_0.mProgram);
	mBufferConfig.mData = (float*)pRender->mView->mData.mGraphics_GL_0.mVertexCurve2Data.mData.mGLArray0.mVertex;
	mBufferConfig.mDataSize = pRender->mView->mData.mGraphics_GL_0.mLengthVertex * sizeof(float);
	//mBufferConfig.mIndex = (int*)pRender->mView->mData.mGraphics_GL_0.mVertexCurve2Data.mData.mGL0.mIndex;
	//mBufferConfig.mIndexSize = pRender->mView->mData.mGraphics_GL_0.mLengthIndex * sizeof(int);

	FCUISAFECALLF(mError, FcUI_Buffer_Array_v3_GL(&pRender->mType->mData.mGraphics_0.mBuffer0, &mBufferConfig));
	//FCUISAFECALLF(mError, FcUI_View_Graphics_GL_0_bufferFree(&pRender->mView->mData.mGraphics_GL_0));
	FCUISAFECALLF(mError, FcUI_Raster(&pRender->mRaster, pConfig));

gError:
	return mError;
}


FCUIDEF FcError_t FcUI_Render_GL0_draw(FcUI_Render_GL0_t* pRender, FcWindow_t* pWindow) {
	const FcPlatform_GL_t* pPlatform_GL;
	FcError_t mError;
	ptrdiff_t i;
	ptrdiff_t x, y, mWidth, mHeight, mTextureImageWidth, mTextureImageHeight;
	pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

	mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pRender && pWindow), FCUI_ERROR_PARAMETERS);

	FCUISAFECALLF(mError, FcUI_Raster_draw(&pRender->mRaster, pWindow));




gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Render_GL0_free(FcUI_Render_GL0_t* pRender) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRender), FCUI_ERROR_PARAMETERS);

	FCUISAFECALLF(mError, FcUI_Buffer_Array_v3_GL_free(&pRender->mType->mData.mGraphics_0.mBuffer0));
	FCUISAFECALLF(mError, FcUI_Raster_free(&pRender->mRaster));
gError:
	return mError;
}

#endif //_FCUI_RENDER_GL0_CONFIG_H_