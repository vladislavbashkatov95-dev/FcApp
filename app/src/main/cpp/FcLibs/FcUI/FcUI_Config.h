#ifndef _FCUI_CONFIG_CONFIG_H_
#define _FCUI_CONFIG_CONFIG_H_

#include "FcUI_Error.h"
#include "FcUI_Setting.h"

#include "FcUI_Config/FcUI_Config_Setting.h"
#include "FcUI_Config/FcUI_Config_GL0.h"

typedef union _FcUI_Config_u {
	FcUI_Config_Graphics_GL_0_t mGraphics_0;
}FcUI_Config_u;

typedef struct _FcUI_Config_t {

	FcUI_Config_Setting_e    mType;
	FcUI_Config_u           mData;

	void (*mResizeWindow)(unsigned width, unsigned height, void* pWindow, void* pGraphics);
	void* mGraphicsData;
}FcUI_Config_t;

FCUIDEF FcError_t				FcUI_Config(void* pUI, void* pConfig);
FCUIDEF FcUI_Config_Setting_e	FcUI_Config_get(FcUI_Config_t* pType);
FCUIDEF FcUI_Program_t*		    FcUI_Config_getProgram(FcUI_Config_t* pType);
FCUIDEF FcError_t				FcUI_Config_free(FcUI_Config_t* pType);



FCUIDEF FcUI_Config_Setting_e	FcUI_Config_get(FcUI_Config_t* pType) {
	FcUI_Config_Setting_e mConfig = FCUI_CONFIG_NONE;
	FCUISAFECALL(mConfig, pType, FCUI_CONFIG_NONE);
	mConfig = pType->mType;
gError:
	return mConfig;
}

FCUIDEF FcUI_Program_t* FcUI_Config_getProgram(FcUI_Config_t* pType) {
	FcUI_Program_t* mProgram = NULL;
	FCUISAFECALL(mProgram, (pType), NULL);
	switch (pType->mType) {
	case FCUI_CONFIG_NONE:
		break;
	case FCUI_CONFIG_GRAPHICS_GL_0:
		mProgram = &pType->mData.mGraphics_0.mProgram;
		break;
	}

gError:
	return mProgram;
}

FCUIDEF FcError_t FcUI_Config_free(FcUI_Config_t* pType) {
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pType), FCUI_ERROR_PARAMETERS);
	switch (pType->mType) {
	case FCUI_CONFIG_NONE:
		break;
	case FCUI_CONFIG_GRAPHICS_GL_0:
		FCUISAFECALLF(mError, FcUI_Config_Graphics_GL_0_free(&pType->mData.mGraphics_0));
		break;
	}
	pType->mType = FCUI_CONFIG_NONE;
	memset(&pType->mData, 0, sizeof(pType->mData));
gError:
	return mError;
}

#endif //_FCUI_Config_CONFIG_H_
