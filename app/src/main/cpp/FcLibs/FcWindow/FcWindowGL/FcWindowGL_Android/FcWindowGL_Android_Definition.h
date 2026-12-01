#ifdef __ANDROID__
#ifndef __FCWINDOWGL_ANDROID_DEFINITION_H__
#define __FCWINDOWGL_ANDROID_DEFINITION_H__

#include "FcWindow/FcWindow/FcWindow_config.h"
//#include "GL/glcorearb.h"

FCDEF size_t FcWindowGL_Android_emptyFunction(size_t uMSG, size_t wParam, size_t lParam, void* pData){return 0;};
FCDEF size_t FcWindowGL_Android_DrawQueue_init(void* pWindow);
FCDEF size_t FcWindowGL_Android_DrawQueue_free(void* pWindow);
FCDEF int FcWindowGL_Android_callback_error(size_t error, void* pWindow);
FCDEF void FcWindowGL_Android_handle(struct android_app *pApp, int32_t cmd);
FCDEF bool FcWindowGL_motionEventFilter(const GameActivityMotionEvent *motionEvent) {
    if (motionEvent == NULL) {
        return false;
    }
    return ((motionEvent->source & AINPUT_SOURCE_CLASS_POINTER) != 0 ||
            (motionEvent->source & AINPUT_SOURCE_CLASS_JOYSTICK) != 0);
}

FCDEF size_t FcWindowGL_Android_DrawQueue_init(void* pWindow) {
    const GLubyte* mStringInfo;
    EGLint mWidth, mHeight;
    FcError_t mError;
    GLint mFlags;
    FcPlatform_GL_t* pPlatform_GL;
    FcWindowGL_Android_t* mWindow;
    FcGL_Context_Window_Options_t mOptions = { 0 };
    mWindow = (FcWindowGL_Android_t*)pWindow;

    //while (!mWindow->mPlatform_Android->mApp->window);

    mOptions.mOptions.sRGB = true;
    mOptions.mOptions.mDebug = true;
    mOptions.mOptions.mWindow = mWindow->mPlatform_Android->mApp->window;
    pPlatform_GL = mWindow->mPlatform_GL;
    mError = FcGL_Context_Window_Native(mWindow->mPlatform_GL, &mWindow->mContext, &mOptions);
    if (mError)
        goto gError;

    eglQuerySurface(mWindow->mPlatform_GL->mPlatform_EGL.mDisplay, mWindow->mContext.mContext.mSurface, EGL_WIDTH, &mWidth);
    eglQuerySurface(mWindow->mPlatform_GL->mPlatform_EGL.mDisplay, mWindow->mContext.mContext.mSurface, EGL_HEIGHT, &mHeight);
    mStringInfo = glGetString(GL_VENDOR);
    printf("%s\n", mStringInfo);
    mStringInfo = glGetString(GL_RENDERER);
    printf("%s\n", mStringInfo);
    mStringInfo = glGetString(GL_VERSION);
    printf("%s\n", mStringInfo);

    mWindow->mWidth = mWidth;
    mWindow->mHeight = mHeight;
    //glGetIntegerv(GL_CONTEXT_FLAGS, &mFlags);
    //if (mFlags & GL_CONTEXT_FLAG_DEBUG_BIT) {
    //    glEnable(GL_DEBUG_OUTPUT);
    //    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        //glDebugMessageCallback(glCallback, NULL);
        //glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
    //}

    return mError;
    gError:
    //if (mError)
    //    SendMessage(mWindow->mWindow, mWindow->mPlatform_WINAPI->mAtom_GL_ERROR, mError, 0);

    *((FcError_t*)& mWindow->mDrawQueue.mErrorStatus) = mError;
    return mError;
}

FCDEF int FcWindowGL_Android_callback_error(size_t error, void* pWindow) {
    FcWindowGL_Android_t* mWindow = (FcWindowGL_Android_t*)pWindow;

    FcWindowGL_DrawQueue_Queue_free(&mWindow->mDrawQueue);
    if (error) {
        FcWindowGL_Android_DrawQueue_free(pWindow);
        //SendMessage(mWindow->mWindow, _FCWINDOWGL_ATOM_WM_GL_ERROR, error, 0);
    }
    return error;
}

FCDEF FcError_t FcWindowGL_Android_GraphicsQueue_setErrorFunction(FcWindowGL_Android_t* pWindow,
                                                                 int (*pFunction)(size_t error, void* data),
                                                                 void* data) {
    return FcWindowGL_DrawQueue_setErrorFunction(&pWindow->mDrawQueue, pFunction, data);
}

FCDEF FcWindow_Error_t FcWindowGL_Android(FcPlatform_Android_t* pPlatform_Android, FcPlatform_GL_t* pPlatform_GL, FcWindowGL_Android_t* pWindow, FcWindow_config_t* pConfig){
    size_t i;
    FcWindow_Error_t mError = FCWINDOW_ERROR_NOERROR;
    struct android_app* mApp = NULL;

    FCWINDOWSAFECALL(mError, pConfig, FCWINDOW_ERROR_FcWindowGL_Android_pConfig);
    FCWINDOWSAFECALL(mError, pPlatform_GL, FCWINDOW_ERROR_FcWindowGL_Android_pPlatform_GL);
    FCWINDOWSAFECALL(mError, pPlatform_Android, FCWINDOW_ERROR_FcWindowGL_Android_pPlatform_Android);
    FCWINDOWSAFECALL(mError, pWindow, FCWINDOW_ERROR_FcWindowGL_Android_pWindow);
    FCWINDOWSAFECALL(mError, pPlatform_Android->mApp, FCWINDOW_ERROR_ANDROID_INTERNAL);

    pWindow->mPlatform_Android = pPlatform_Android;
    pWindow->mPlatform_GL = pPlatform_GL;

    if (pConfig->mCallbackWindow){
        pWindow->FcWindow_callbackWindow = pConfig->mCallbackWindow;
        pWindow->pData = pConfig->mCallbackData;

    }else{
        pWindow->FcWindow_callbackWindow = FcWindowGL_Android_emptyFunction;
    }

    mApp = pPlatform_Android->mApp;

    mApp->onAppCmd = FcWindowGL_Android_handle;
    mApp->userData = pWindow;
    android_app_set_motion_event_filter(mApp, FcWindowGL_motionEventFilter);




    //pWindow->mSensorManager = ASensorManager_getInstance();
    //pWindow->mAccelerometerSensor = ASensorManager_getDefaultSensor(pWindow->mSensorManager, ASENSOR_TYPE_ACCELEROMETER);
    //pWindow->mSensorEventQueue = ASensorManager_createEventQueue(pWindow->mSensorManager, state->looper, LOOPER_ID_USER, NULL, NULL);
    return mError;
    gError:
    FcWindowGL_Android_free(pWindow);
    return mError;
}

//FCDEF size_t FcWindowGL_getMouse_State_Android(const FcWindowGL_Android_t* pWindow){
//   return pWindow ? pWindow->mMouseStatus : 0;
//}

FCDEF size_t FcWindowGL_Android_getHeight(const FcWindowGL_Android_t* pWindow){
    return pWindow ? pWindow->mHeight : 0;
}

FCDEF size_t FcWindowGL_Android_getWidth(const FcWindowGL_Android_t* pWindow){
    return pWindow ? pWindow->mWidth : 0;
}

FCDEF size_t FcWindowGL_Android_getClientWidth(const FcWindowGL_Android_t* pWindow){
    return pWindow ? pWindow->mWidth : 0;
}

FCDEF size_t FcWindowGL_Android_getClientHeight(const FcWindowGL_Android_t* pWindow){
    return pWindow ? pWindow->mHeight : 0;
}

FCDEF FcPlatform_GL_t*  FcWindowGL_Android_getPlatform_GL(const FcWindowGL_Android_t* pWindow){
    return pWindow ? pWindow->mPlatform_GL : NULL;
}


FCDEF void FcWindowGL_Android_handle(struct android_app *pApp, int32_t cmd) {
    FcError_t mError = FCWINDOW_ERROR_NOERROR;
    FcWindowGL_Android_t* mWindow = NULL;

    if (pApp && pApp->userData) {
        mWindow = (FcWindowGL_Android_t*)pApp->userData;
    }

    switch (cmd) {
        case APP_CMD_INIT_WINDOW:
            if (mWindow && pApp->window) {
                FcAlgo_ProducerConsumer_Data_t mData;
                
                mWindow->mWidth = (size_t)ANativeWindow_getWidth(pApp->window);
                mWindow->mHeight = (size_t)ANativeWindow_getHeight(pApp->window);
                
                mData.id = e_FcAlgo_callFunction_fp;
                mData.s0.p_v = FcWindowGL_Android_DrawQueue_init;
                mData.s1.v = mWindow;
                mData.s2.v = NULL;
                
                FCWINDOWSAFECALLF(mError, FcWindowGL_DrawQueue(&mWindow->mDrawQueue));
                FCWINDOWSAFECALLF(mError, FcWindowGL_DrawQueue_push(&mWindow->mDrawQueue, &mData));
                FCWINDOWSAFECALLF(mError, FcWindowGL_Android_GraphicsQueue_setErrorFunction(mWindow, FcWindowGL_Android_callback_error, mWindow));
                
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_CREATE, 0, 0, mWindow->pData));
            }
            break;

        case APP_CMD_TERM_WINDOW:
            if (mWindow) {
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_DESTROY, 0, 0, mWindow->pData));
                FCWINDOWSAFECALLF(mError, FcWindowGL_Android_free(mWindow));
            }
            break;

        case APP_CMD_WINDOW_RESIZED:
        case APP_CMD_CONFIG_CHANGED: 
            if (mWindow && pApp->window) {
                mWindow->mWidth = (size_t)ANativeWindow_getWidth(pApp->window);
                mWindow->mHeight = (size_t)ANativeWindow_getHeight(pApp->window);
                
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_RESIZE, mWindow->mWidth, mWindow->mHeight, mWindow->pData));
            }
            break;

        case APP_CMD_GAINED_FOCUS:
            if (mWindow) {
            }
            break;

        case APP_CMD_LOST_FOCUS:
            if (mWindow) {
            }
            break;

        default:
            break;
    }

    return;

gError:
    if (mWindow != NULL) {
        mWindow->mError = mError;
    }
}

FCDEF void FcWindowGL_Android_handleInput(struct android_app *pApp) {
    FcError_t mError = FCERROR_NOERROR;
    FcWindowGL_Android_t* mWindow = (FcWindowGL_Android_t*)pApp->userData;
    struct android_input_buffer *inputBuffer = android_app_swap_input_buffers(pApp);
    
    if (!inputBuffer || !mWindow) {
        return;
    }

    for (uint64_t i = 0; i < inputBuffer->motionEventsCount; i++) {
        GameActivityMotionEvent motionEvent = inputBuffer->motionEvents[i];
        int32_t action_masked = motionEvent.action & AMOTION_EVENT_ACTION_MASK;
        
        int32_t pointerIndex = (motionEvent.action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
        GameActivityPointerAxes pointer = motionEvent.pointers[pointerIndex];
        
        float x = GameActivityPointerAxes_getX(&pointer);
        float y = (float)FcWindowGL_Android_getHeight(mWindow) - GameActivityPointerAxes_getY(&pointer);

        if (motionEvent.buttonState != 0) {
            switch (action_masked) {
                case AMOTION_EVENT_ACTION_DOWN:
                case AMOTION_EVENT_ACTION_UP: {
                    size_t fcWindowEvent = 0;
                    bool isPress = (action_masked == AMOTION_EVENT_ACTION_DOWN);
                    
                    if (motionEvent.buttonState & AMOTION_EVENT_BUTTON_PRIMARY) {
                        fcWindowEvent = isPress ? FCWINDOW_MOUSE_Left_PRESS : FCWINDOW_MOUSE_Left_RELEASE;
                    } else if (motionEvent.buttonState & AMOTION_EVENT_BUTTON_SECONDARY) {
                        fcWindowEvent = isPress ? FCWINDOW_MOUSE_Right_PRESS : FCWINDOW_MOUSE_Right_RELEASE;
                    } else if (motionEvent.buttonState & AMOTION_EVENT_BUTTON_TERTIARY) {
                        fcWindowEvent = isPress ? FCWINDOW_MOUSE_Middle_PRESS : FCWINDOW_MOUSE_Middle_RELEASE;
                    } else if (motionEvent.buttonState & AMOTION_EVENT_BUTTON_BACK) {
                        fcWindowEvent = isPress ? FCWINDOW_MOUSE_Back_PRESS : FCWINDOW_MOUSE_Back_RELEASE;
                    } else if (motionEvent.buttonState & AMOTION_EVENT_BUTTON_FORWARD) {
                        fcWindowEvent = isPress ? FCWINDOW_MOUSE_Forward_PRESS : FCWINDOW_MOUSE_Forward_RELEASE;
                    }
                    
                    if (fcWindowEvent != 0) {
                        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(fcWindowEvent, (ptrdiff_t)x, (ptrdiff_t)y, mWindow->pData));
                        mWindow->mMouseX = x;
                        mWindow->mMouseY = y;
                    }
                    break;
                }
                
                case AMOTION_EVENT_ACTION_MOVE: {
                    for (uint32_t p = 0; p < motionEvent.pointerCount; p++) {
                        GameActivityPointerAxes mPointer = motionEvent.pointers[p];
                        float mx = GameActivityPointerAxes_getX(&mPointer);
                        float my = (float)FcWindowGL_Android_getHeight(mWindow) - GameActivityPointerAxes_getY(&mPointer);
                        
                        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_MOUSE_Motion, (ptrdiff_t)mx, (ptrdiff_t)my, mWindow->pData));
                        mWindow->mMouseX = mx;
                        mWindow->mMouseY = my;
                    }
                    break;
                }
                
                case AMOTION_EVENT_ACTION_SCROLL: {
                    float scrollV = GameActivityPointerAxes_getAxisValue(&pointer, AMOTION_EVENT_AXIS_VSCROLL);
                    float scrollH = GameActivityPointerAxes_getAxisValue(&pointer, AMOTION_EVENT_AXIS_HSCROLL);
                    
                    if (fabsf(scrollV) > 0.01f) {
                        size_t fcWindowEvent = (scrollV > 0.0f) ? FCWINDOW_MOUSE_ScrollUp : FCWINDOW_MOUSE_ScrollDown;
                        ptrdiff_t wParam = (ptrdiff_t)(fabsf(scrollV) * 100.0f);
                        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(fcWindowEvent, wParam, 0, mWindow->pData));
                    }
                    if (fabsf(scrollH) > 0.01f) {
                        size_t fcWindowEvent = (scrollH > 0.0f) ? FCWINDOW_MOUSE_ScrollUp : FCWINDOW_MOUSE_ScrollDown;
                        ptrdiff_t lParam = (ptrdiff_t)(fabsf(scrollH) * 100.0f);
                        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(fcWindowEvent, 0, lParam, mWindow->pData));
                    }
                    break;
                }
            }
        } 
        else {
            size_t fcWindowEvent = 0;
            switch (action_masked) {
                case AMOTION_EVENT_ACTION_DOWN:         fcWindowEvent = FCWINDOW_TOUCH_TAP_PRESS; break;
                case AMOTION_EVENT_ACTION_UP:           fcWindowEvent = FCWINDOW_TOUCH_TAP_RELEASE; break;
                case AMOTION_EVENT_ACTION_POINTER_DOWN: fcWindowEvent = FCWINDOW_TOUCH_TAPS_PRESS; break;
                case AMOTION_EVENT_ACTION_POINTER_UP:   fcWindowEvent = FCWINDOW_TOUCH_TAPS_ONE_RELEASE; break;
                case AMOTION_EVENT_ACTION_CANCEL:       fcWindowEvent = 0; break;
                
                case AMOTION_EVENT_ACTION_MOVE: {
                    for (uint32_t p = 0; p < motionEvent.pointerCount; p++) {
                        GameActivityPointerAxes tPointer = motionEvent.pointers[p];
                        float tx = GameActivityPointerAxes_getX(&tPointer);
                        float ty = (float)FcWindowGL_Android_getHeight(mWindow) - GameActivityPointerAxes_getY(&tPointer);
                        
                        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_TOUCH_TAP_MOVE, (ptrdiff_t)tx, (ptrdiff_t)ty, mWindow->pData));
                        mWindow->mMouseX = tx;
                        mWindow->mMouseY = ty;
                    }
                    break;
                }
            }
            if (fcWindowEvent != 0) {
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(fcWindowEvent, (ptrdiff_t)x, (ptrdiff_t)y, mWindow->pData));
                mWindow->mMouseX = x;
                mWindow->mMouseY = y;
            }
        }
    }
    android_app_clear_motion_events(inputBuffer);

    for (uint64_t i = 0; i < inputBuffer->keyEventsCount; i++) {
        GameActivityKeyEvent keyEvent = inputBuffer->keyEvents[i];
        int32_t mKeyCode = keyEvent.keyCode;
        int32_t mModifiers = 0;
        
        if (keyEvent.metaState & AMETA_SHIFT_ON) mModifiers |= FCWINDOW_KEYBOARD_MODIFIER_SHIFT;
        if (keyEvent.metaState & AMETA_CTRL_ON)  mModifiers |= FCWINDOW_KEYBOARD_MODIFIER_CTRL;
        if (keyEvent.metaState & AMETA_ALT_ON)   mModifiers |= FCWINDOW_KEYBOARD_MODIFIER_ALT;
        
        switch (keyEvent.action) {
            case AKEY_EVENT_ACTION_DOWN:
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_KEYBOARD_PRESS, mKeyCode, mModifiers, mWindow->pData)); 
                break;
            case AKEY_EVENT_ACTION_UP:
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_KEYBOARD_RELEASE, mKeyCode, mModifiers, mWindow->pData)); 
                break;
            case AKEY_EVENT_ACTION_MULTIPLE:
                FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_KEYBOARD_AUTO_REPEAT, mKeyCode, mModifiers, mWindow->pData)); 
                break;
        }
    }
    android_app_clear_key_events(inputBuffer);

gError:
    return;
}

FcError_t FcWindowGL_Android_dispatch(FcWindowGL_Android_t* pWindow) {
    FcWindow_Error_t mError;
    struct android_app* mApp;
    int events;
    struct android_poll_source* pSource;
    int result;

    mError = FCERROR_NOERROR;
    mApp = NULL;
    events = 0;
    pSource = NULL;

    if (!pWindow) {
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }

    if (!pWindow->mPlatform_Android) {
        mError = FCWINDOW_ERROR_ANDROID_INTERNAL;
        goto gError;
    }

    mApp = pWindow->mPlatform_Android->mApp;
    if (!mApp) {
        mError = FCWINDOW_ERROR_ANDROID_INTERNAL;
        goto gError;
    }

    mApp->userData = pWindow;

    while (mApp->destroyRequested == 0) {
        events = 0;
        pSource = NULL;

        result = ALooper_pollOnce(-1, NULL, &events, (void**)(&pSource));

        switch (result) {
            case ALOOPER_POLL_TIMEOUT:
            case ALOOPER_POLL_WAKE:
                break;

            case ALOOPER_POLL_ERROR:
                mError = FCWINDOW_ERROR_ANDROID_INTERNAL;
                goto gError;

            case ALOOPER_POLL_CALLBACK:
                break;

            default:
                if (pSource != NULL) {
                    pSource->process(mApp, pSource);
                }
                break;
        }

        if (mApp->userData != NULL) {
            FcWindowGL_Android_handleInput(mApp);

            if (pWindow->mDrawQueue.mErrorStatus || pWindow->mError) {
                break;
            }
        }
    }

    if (pWindow->mError) {
        mError = pWindow->mError;
    }
    if (pWindow->mDrawQueue.mErrorStatus) {
        mError = pWindow->mDrawQueue.mErrorStatus;
    }

    gError:
    return mError;
}


FCDEF FcError_t FcWindowGL_Android_GraphicsQueue_Callback_free(FcWindowGL_Android_t* pWindow) {
    return FcWindowGL_DrawQueue_Callback_free(&pWindow->mDrawQueue);
}

FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_push(FcWindowGL_Android_t* pWindow, size_t(*pFunction)(FcWindowGL_Android_t* pWindow, void* data), void* data){
    FcError_t mError;
    FcAlgo_ProducerConsumer_Data_t mData = { 0 };
    mData.id = e_FcAlgo_callFunction_fpp;
    mData.s0.p_vv = (size_t(*)(void*, void*))(pFunction);
    mData.s1.v = pWindow;
    mData.s2.v = data;
    mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
    return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_Android_GraphicsQueue_pushCallback(FcWindowGL_Android_t* pWindow, size_t(*pFunction)(FcWindowGL_Android_t* pWindow, void* data), void* data){
    FcError_t mError;
    FcAlgo_ProducerConsumer_Data_t mData = { 0 };
    mData.id = e_FcAlgo_callbackFunction_fpp;
    mData.s0.p_vv = (size_t(*)(void*, void*))pFunction;
    mData.s1.v = pWindow;
    mData.s2.v = data;
    mError = FcWindowGL_DrawQueue_Callback_init(&pWindow->mDrawQueue, &mData);

    return mError;
}

FCDEF FcError_t FcWindowGL_Android_GraphicsQueue_sync(FcWindowGL_Android_t* pWindow){
    FcError_t mError;
    mError = FcWindowGL_DrawQueue_sync(&pWindow->mDrawQueue);

    return mError;
}

FCDEF size_t FcWindowGL_Android_DrawQueue_free(void* pWindow) {
    FcWindowGL_Android_t* mWindow = (FcWindowGL_Android_t*)pWindow;
    FcError_t mError = FcGL_Context_Window_Native_free(mWindow->mPlatform_GL, &mWindow->mContext);
    if (mError) {
        goto gError;
    }
    return mError;
    gError:
    *((FcError_t*)&mWindow->mDrawQueue.mErrorStatus) = mError;
    return mError;
}

FCDEF FcWindow_Error_t FcWindowGL_Android_free(FcWindowGL_Android_t* pWindow){
    FcAlgo_ProducerConsumer_Data_t mData = { 0 };
    FcWindow_Error_t mError = FCERROR_NOERROR;
    if (!pWindow){
        mError = FCWINDOW_ERROR_PARAMETER_0;
        goto gError;
    }

    mData.id = e_FcAlgo_callFunction_fp;
    mData.s0.p_v = FcWindowGL_Android_DrawQueue_free;
    mData.s1.v = pWindow;
    mData.s2.v = NULL;

    mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
    if (mError)
        goto gError;
    mError = FcWindowGL_DrawQueue_free(&pWindow->mDrawQueue);
    if (mError)
        goto gError;


    gError:
    if (pWindow)
        memset(pWindow, 0, sizeof(*pWindow));
    return mError;
}


#endif
#endif