#ifndef _FCUI_CONFIG_DEFINITION_H_
#define _FCUI_CONFIG_DEFINITION_H_


FCUIDEF FcError_t FcUI_Config(void* pUI, void* pConfig) {
	FcUI_Setting_t* mConfig;
	FcUI_t* mUI;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, pUI, FCUI_ERROR_PARAMETERS);
	FCUISAFECALL(mError, pConfig, FCUI_ERROR_PARAMETERS);
	mUI = (FcUI_t*)pUI;
	mConfig = (FcUI_Setting_t*)pConfig;

	mError = FCUI_ERROR_NOERROR;
	if (pConfig) {
		switch (mConfig->mGraphicsConfig.mTypeConfig) {
		case FCUI_CONFIG_NONE:
			break;
		case FCUI_CONFIG_GRAPHICS_GL_0:
			FCUISAFECALLF(mError, FcUI_Config_Graphics_GL_0(&mUI->mConfig.mData.mGraphics_0, &mConfig->mGraphicsConfig, &mUI->mWindow, &mUI->mFont, &mConfig->mObjects));
			mUI->mConfig.mResizeWindow = FcUI_Render_GL_0_resizeWindow;
			mUI->mConfig.mGraphicsData = &mUI->mConfig.mData.mGraphics_0;
			break;
		}
		mUI->mConfig.mType = mConfig->mGraphicsConfig.mTypeConfig;
	}
gError:
	return mError;
}


#endif