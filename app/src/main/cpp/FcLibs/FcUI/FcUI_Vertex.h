#ifndef _FCUI_VERTEX_H_
#define _FCUI_VERTEX_H_

#include <FcUI/FcUI_Setting.h>
#include <FcUI/FcUI_Error.h>

#include <FcUI/FcUI_Vertex/FcUI_Vertex_Config.h>

typedef enum _FcUI_Pictogram_e {
	FCUI_PICTOGRAM_CLOSE_0
}FcUI_Pictogram_e;

typedef struct _FcUI_Vertex_t{
	size_t mNumberObjects;
	struct {
		FcUI_Pictogram_e					mPictogram;
		struct FcUI_Object_Vertex_Close_t	mClose;
	}mObject[1];
}FcUI_Vertex_t;

FCUIDEF FcError_t FcUI_Vertex(FcUI_Vertex_t* pVertex);


FCUIDEF FcError_t FcUI_Vertex(FcUI_Vertex_t* pVertex) {
	size_t i;
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pVertex), FCUI_ERROR_PARAMETERS);

	pVertex->mNumberObjects = 1;
	pVertex->mObject->mPictogram = FCUI_PICTOGRAM_CLOSE_0;
	pVertex->mObject->mClose.mNumberVertex = FcUI_Object_Vertex_Close.mNumberVertex;
	for (i = 0; i < pVertex->mObject->mClose.mNumberVertex; i++) {
		pVertex->mObject->mClose.mVertex[i][0] = FcUI_Object_Vertex_Close.mVertex[i][0];
		pVertex->mObject->mClose.mVertex[i][1] = FcUI_Object_Vertex_Close.mVertex[i][1];
	}

gError:
	return mError;
}


#endif //_FCUI_VERTEX_H_