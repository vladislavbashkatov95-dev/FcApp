#ifndef _FCUI_VIEW_DEFINITION_H_
#define _FCUI_VIEW_DEFINITION_H_

FCUIDEF FcError_t FcUI_View(void* pUI, void* pConfig) {
    FcUI_t* mUI;
    FcUI_Setting_t* mConfig;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
    FCUISAFECALL(mError, (pConfig), FCUI_ERROR_PARAMETERS);
    mUI = (FcUI_t*)pUI;
    mConfig = (FcUI_Setting_t*)pConfig;
    switch (FcUI_Config_get(&mUI->mConfig)) {
    default:
    case FCUI_CONFIG_NONE:
        break;
    case FCUI_CONFIG_GRAPHICS_GL_0:
        FCUISAFECALLF(mError, FcUI_View_Graphics_GL_0(&mUI->mConfig.mData.mGraphics_0, &mUI->mView.mData.mGraphics_GL_0, &mUI->mFont, &mUI->mWindow, &mConfig->mObjects, FcUI_Config_get(&mUI->mConfig)));
        break;
    }
    mUI->mView.mConfig = &mUI->mConfig;
    mUI->mView.mFont = &mUI->mFont;

gError:
    return mError;
}

#endif