#ifndef _FCUI_ACTIVITY_DEFINITION_H_
#define _FCUI_ACTIVITY_DEFINITION_H_


FCUIDEF FcError_t FcUI_Activity(void* pUI, void* pConfig) {
    FcUI_t* mUI;
    FcUI_Config_Setting_e mConfig;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pUI), FCUI_ERROR_PARAMETERS);
    FCUISAFECALL(mError, (pConfig), FCUI_ERROR_PARAMETERS);
    mUI = (FcUI_t*)pUI;
    mUI->mActivity.mView = &mUI->mView;

    mConfig = FcUI_Config_get(&mUI->mConfig);
    switch (mConfig) {
    default:
    case FCUI_CONFIG_NONE:
        break;
    case FCUI_CONFIG_GRAPHICS_GL_0:
        FCUISAFECALLF(mError, FcUI_Activity_GL0(&mUI->mActivity.mData.mGraphics_GL_0, &mUI->mView));
        break;
    }
gError:
    return mError;
}

#endif //_FCUI_ACTIVITY_DEFINITION_H_