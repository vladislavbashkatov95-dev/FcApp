#ifndef _FCUI_VIEW_GRAPHICS_GL_0_H_
#define _FCUI_VIEW_GRAPHICS_GL_0_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Window.h"
#include "FcUI/FcUI_Font.h"
#include "FcUI/FcUI_Config.h"
#include "FcUI/FcUI_Object/FcUI_Object_Info.h"
//#include "FcUI_Object/FcUI_Object_Type.h"
//#include "FcUI_View/FcUI_View_Field_Config.h"

typedef struct _FcUI_View_Graphics_GL_0_t {

	size_t								mNumberObjects;
	size_t								mLengthVertex;
	size_t								mNumberIndices;

	FcUI_View_Info_t*					mDrawElement2Info;
	FcUI_View_Vertex_Info_t				mVertexCurve2Data;
	
	FcUI_Memory_t*						mBufferMemory;
	FcUI_Memory_t*						mViewMemory;
}FcUI_View_Graphics_GL_0_t;

FCUIDEF FcError_t FcUI_View_Graphics_GL_0(FcUI_Config_Graphics_GL_0_t* pGraphics_0, FcUI_View_Graphics_GL_0_t* pView, FcUI_Font_t* pFont, FcUI_Window_t* pWindow, FcUI_Object_t* pObject, FcUI_Config_Setting_e pConfig);
FCUIDEF FcError_t FcUI_View_Graphics_GL_0_free(FcUI_View_Graphics_GL_0_t* pView);

FCUIDEF FcError_t FcUI_View_Graphics_GL_0(FcUI_Config_Graphics_GL_0_t* pGraphics_0, FcUI_View_Graphics_GL_0_t* pView, FcUI_Font_t* pFont, FcUI_Window_t* pWindow, FcUI_Object_t* pObject, FcUI_Config_Setting_e pConfig) {
	size_t mVertexSize, mRectangleCounter, mInfoSize, i, j;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pView && pFont && pWindow && pConfig), FCUI_ERROR_PARAMETERS);

	mRectangleCounter = FcUI_Objects_info_getNumberDrawElements(pObject, pFont, pConfig);
	mInfoSize = FcUI_Objects_info_getInfoLengthCurve(pObject);
	
	mVertexSize = mRectangleCounter * sizeof(*pView->mVertexCurve2Data.mData.mGLArray0.mVertex);
	mInfoSize *= sizeof(FcUI_View_Info_t);

	FCUISAFECALLF(mError, FcUI_Memory(&pView->mBufferMemory, mVertexSize, 1));
	FCUISAFECALLF(mError, FcUI_Memory(&pView->mViewMemory, mInfoSize, 1));

	pView->mLengthVertex = mVertexSize / sizeof(float);
	pView->mNumberIndices = mRectangleCounter * 6;
	pView->mVertexCurve2Data.mType = FCUI_CONFIG_GRAPHICS_GL_0;
	pView->mVertexCurve2Data.mData.mGLArray0.mVertex = (float (*)[6][3][4])FcUI_Memory_getData(pView->mBufferMemory, 0, mVertexSize);
	pView->mVertexCurve2Data.mData.mGLArray0.mOffsetVertex = 0;

	pView->mDrawElement2Info = (FcUI_View_Info_t*)FcUI_Memory_getData(pView->mViewMemory, 0, mInfoSize);
	pView->mNumberObjects = FcUI_Objects_info_setDrawElementInfo(pView->mDrawElement2Info, &pView->mVertexCurve2Data, pObject, pFont, pConfig);

	for (i = j = 0; i < pView->mNumberObjects; i++) {
		switch (pView->mDrawElement2Info[i].mTypeObject) {
			case FCUI_OBJECT_BUTTON:
				pView->mDrawElement2Info[i].mTexture = &pGraphics_0->mTexture.mTexture;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_TEXTVIEW:
				pView->mDrawElement2Info[i].mTexture = &pGraphics_0->mTexture.mTexture;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_RADIOBUTTON:
				pView->mDrawElement2Info[i].mTexture = &pGraphics_0->mTexture.mTexture;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_SLIDER:
				pView->mDrawElement2Info[i].mTexture = &pGraphics_0->mTexture.mTexture;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_GRAPH:
				pView->mDrawElement2Info[i].mTexture = &pGraphics_0->mTexture.mTexture;
				pView->mDrawElement2Info[i].mTextureGraph = &pGraphics_0->mTextureGraph[j].mTexture;
				j++;
				break;
			case FCUI_OBJECT_FONTCONFIG:
				pView->mDrawElement2Info[i].mTexture = NULL;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_PROGRAM:
				pView->mDrawElement2Info[i].mTexture = NULL;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
			case FCUI_OBJECT_FONTTEXT:
				pView->mDrawElement2Info[i].mTexture = NULL;
				pView->mDrawElement2Info[i].mTextureGraph = NULL;
				break;
		}
	}
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_View_Graphics_GL_0_free(FcUI_View_Graphics_GL_0_t* pView) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pView), FCUI_ERROR_PARAMETERS);
	FcUI_Memory_free(&pView->mBufferMemory);
	FcUI_Memory_free(&pView->mViewMemory);
	memset(pView, 0, sizeof(*pView));
gError:
	return mError;
}

#endif //_FCUI_VIEW_GRAPHICS_GL_0_H_