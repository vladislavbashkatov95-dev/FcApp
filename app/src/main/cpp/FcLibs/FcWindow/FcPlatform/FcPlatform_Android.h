#ifdef __ANDROID__
#ifndef FCLIBS_FCPLATFORM_ANDROID_H
#define FCLIBS_FCPLATFORM_ANDROID_H

#include "../FcConfig.h"
#include "../FcError.h"
#include "FcPlatform_EGL.h"
#include <game-activity/native_app_glue/android_native_app_glue.h>
#include <game-activity/GameActivity.h>
#include <game-activity/GameActivityEvents.h>

typedef struct FcPlatform_Android_t FcPlatform_Android_t;

typedef struct FcPlatform_Android_t{

    struct android_app*     mApp;

}FcPlatform_Android_t;

FCDEF FcError_t FcPlatform_Android(FcPlatform_Android_t* pPlatform);
FCDEF FcError_t FcPlatform_Android_free(FcPlatform_Android_t* pPlatform);




FCDEF FcError_t FcPlatform_Android(FcPlatform_Android_t* pPlatform){
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FCLIBSSAFECALL(mError, (pPlatform), FCWINDOW_ERROR_PARAMETER_0);

gError:
    return mError;
}


FCDEF FcError_t FcPlatform_Android_free(FcPlatform_Android_t* pPlatform){
    FcError_t mError = FCWINDOW_ERROR_NOERROR;

    FCLIBSSAFECALL(mError, (pPlatform), FCWINDOW_ERROR_PARAMETER_0);


gError:
    return mError;
}


#endif // FCLIBS_FCPLATFORM_ANDROID_H
#endif
