#ifndef _FCUI_RENDER_DEFINITION_H_
#define _FCUI_RENDER_DEFINITION_H_


FCUIDEF FcError_t FcUI_Render(void* pUI, void* pConfig) {
	FcUI_t* mUI;
	FcUI_Setting_t* mConfig;
	FcError_t mError;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	FCUISAFECALL(mError, (pConfig), FCUI_ERROR_PARAMETERS);
	mError = FCUI_ERROR_NOERROR;
	mUI = (FcUI_t*)pUI;
	mConfig = (FcUI_Setting_t*)pConfig;

	switch (mConfig->mGraphicsConfig.mTypeConfig) {
	default:
	case FCUI_CONFIG_NONE: break;
	case FCUI_CONFIG_GRAPHICS_GL_0: mError = FcUI_Render_Graphics_GL(&mUI->mRender, &mUI->mWindow, &mUI->mView, &mUI->mViewField, &mUI->mConfig); break;
	}

gError:
	return mError;
}


#endif