#ifndef _FCUI_RASTER_H_
#define _FCUI_RASTER_H_

#include "FcUI_Setting.h"
#include "FcUI_Error.h"

#include "FcUI_View.h"
#include "FcUI_Raster/FcUI_Raster_GL0.h"
#include "FcUI_Algo.h"
#include "FcUI_Texture.h"

typedef enum _FcUI_Raster_Type_e {
	FCUI_RASTER_NONE,
	FCUI_RASTER_GL0
}FcUI_Raster_Type_e;

typedef struct _FcUI_Raster_Config_t {
	FcUI_Raster_Type_e		mRaster;
	FcUI_Config_t*			mType;
	FcUI_View_t*			mView;
	FcUI_View_Field_t*		mViewField;
	FcImage_FcFont_RGBA_t*			mImage;
    FcUI_Texture_2D_GL_t*	mTexture;
	FcUI_Window_t*			mWindow;
}FcUI_Raster_Config_t;

typedef union _FcUI_Raster_Type_u {
	FcUI_Raster_GL0_t		mGL0;
}FcUI_Raster_Type_u;

typedef struct _FcUI_Raster_t {
	FcUI_Raster_Type_e	mType;
	void*				mDataRenderScene;
	FcUI_Raster_Type_u	mData;
	PFNFCWINDOWPUSHGRAPHICSQUEUEPROC mRenderSceneFunction;
	FcError_t(*mRenderFunction)(void* pRaster, FcWindow_t* pWindow);
}FcUI_Raster_t;

FCUIDEF FcError_t FcUI_Raster(FcUI_Raster_t* pRaster, FcUI_Raster_Config_t* pConfig);
FCUIDEF FcError_t FcUI_Raster_drawOutline(FcUI_Raster_t* pRaster);
FCUIDEF FcError_t FcUI_Raster_set_RenderScene(FcUI_Raster_t* pRaster, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC mRenderSceneFunction, void* pData);
FCUIDEF FcError_t FcUI_Raster_draw(FcUI_Raster_t* pRaster, FcWindow_t* pWindow);
FCUIDEF FcError_t FcUI_Raster_free(FcUI_Raster_t* pRaster);


FCUIDEF FcError_t FcUI_Raster(FcUI_Raster_t* pRaster, FcUI_Raster_Config_t* pConfig) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster && pConfig), FCUI_ERROR_PARAMETERS);
	
	switch (pConfig->mRaster) {
	case FCUI_RASTER_NONE:
		break;
	case FCUI_RASTER_GL0:
		FCUISAFECALLF(mError, FcUI_Raster_GL0(&pRaster->mData.mGL0, pConfig->mView, pConfig->mWindow, pConfig->mType));
		pRaster->mRenderFunction = FcUI_Raster_GL0_Graphics_Render;
		pRaster->mRenderSceneFunction = NULL;
		pRaster->mType = FCUI_RASTER_GL0;
		break;
	}

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Raster_set_RenderScene(FcUI_Raster_t* pRaster, PFNFCWINDOWPUSHGRAPHICSQUEUEPROC mRenderSceneFunction, void* pData) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster), FCUI_ERROR_PARAMETERS);
	pRaster->mDataRenderScene = pData;
	pRaster->mRenderSceneFunction = mRenderSceneFunction;
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Raster_draw(FcUI_Raster_t* pRaster, FcWindow_t* pWindow) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster), FCUI_ERROR_PARAMETERS);
	FCUISAFECALL(mError, (pRaster->mRenderFunction), FCUI_ERROR_FCUI_RASTER_DRAW_MRENDERFUNCTION_NULL);

	if (pRaster->mRenderSceneFunction) pRaster->mRenderSceneFunction(pWindow, pRaster->mDataRenderScene);
	if (pRaster->mRenderFunction) pRaster->mRenderFunction(&pRaster->mData, pWindow);

	//FCUISAFECALLF(mError, FcUI_Render_Texture_Atlas(pRaster->mView->mData.mBasic.mFontAtlasData, pRaster->mImage, pRaster->mView->mData.mBasic.mFontAtlasLength));


gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Raster_free(FcUI_Raster_t* pRaster) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster), FCUI_ERROR_PARAMETERS);

	switch (pRaster->mType) {
	case FCUI_RASTER_NONE:
		break;
	case FCUI_RASTER_GL0:
		FCUISAFECALLF(mError, FcUI_Raster_GL0_free(&pRaster->mData.mGL0));
		break;
	}
gError:
	return mError;
}

#endif //_FCUI_RASTER_H_