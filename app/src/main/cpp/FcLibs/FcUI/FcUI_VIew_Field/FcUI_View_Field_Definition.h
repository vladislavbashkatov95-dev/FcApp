#ifndef _FCUI_VIEW_FIELD_DEFINITION_H_
#define _FCUI_VIEW_FIELD_DEFINITION_H_


FCUIDEF FcError_t FcUI_View_Field(void* pUI, void* pConfig) {
	FcUI_t* mUI;
	FcUI_Setting_t* mConfig;
	size_t x, y, mWidth, mHeight;
	FcUI_View_Info_t* mInfo;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
	FCUISAFECALL(mError, (pConfig), FCUI_ERROR_PARAMETERS);
	mUI = (FcUI_t*)pUI;
	mConfig = (FcUI_Setting_t*)pConfig;

	mWidth = FcUI_Window_getClientWidth(&mUI->mWindow);
	mHeight = FcUI_Window_getClientHeight(&mUI->mWindow);

	mUI->mViewField.mField = (FcUI_View_Info_t**)FcMemory(mWidth * mHeight * sizeof(FcUI_View_Info_t*), 64);

	FCUISAFECALL(mError, mUI->mViewField.mField, FCUI_ERROR_OOM);


	mUI->mViewField.mWidth = mWidth;
	mUI->mViewField.mHeight = mHeight;
	mUI->mViewField.pWindow = &mUI->mWindow;

	
	switch (mConfig->mGraphicsConfig.mTypeConfig) {
	case FCUI_CONFIG_NONE:
		break;
	case FCUI_CONFIG_GRAPHICS_GL_0:
		FcUI_View_Field_init(&mUI->mViewField, mUI->mView.mData.mGraphics_GL_0.mDrawElement2Info, mUI->mView.mData.mGraphics_GL_0.mNumberObjects);
		break;
	}

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_View_Field_free(FcUI_View_Field_t* pView) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, pView, FCUI_ERROR_PARAMETERS);
	FcMemory_free(pView->mField);
	memset(pView, 0, sizeof(*pView));

gError:
	return mError;
}

#endif //_FCUI_VIEW_FIELD_DEFINITION_H_