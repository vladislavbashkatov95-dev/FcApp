#ifndef _FCUI_LAYER_INPUT_H_
#define _FCUI_LAYER_INPUT_H_


#include "FcNN_Setting.h"
//#include "FcNN_Layer.h"

typedef struct _FcNN_Input_Config_t {
    NN_LAYER_TYPE             mTypeLayer;
    size_t                    mInputLength;
    size_t                    mOutputLength;
    FcNN_Layer_u*             mNextLayer;
}FcNN_Input_Config_t;

typedef struct _FcNN_Input_t FcNN_Input_t;
struct _FcNN_Input_t {
    FcNN_Layer_u* mNextLayer;
    NN_LAYER_TYPE mTypeLayer;

    void (*mForward)(FcNN_Input_t* mCurr, FcNN_Layer_t* pPrev);
    void (*mBackward)(FcNN_Input_t* mCurr, FcNN_Layer_t* pPrev, float learningRate);
    void (*mUpdate)(FcNN_Input_t* mCurr);

    float (*mActivation)(float);
    float (*mGradient)(float);
    float* mOutput;
    float* mError;
    size_t mInputLength;
    size_t mOutputLength;

};


FCNNDEF void FcNN_Input_forward(FcNN_Input_t* pInput, FcNN_Layer_t* pPrev);
FCNNDEF void FcNN_Input_backward(FcNN_Input_t* pInput, FcNN_Layer_t* pPrev, float learningRate);
FCNNDEF void FcNN_Input_update(FcNN_Input_t* pInput);

FCNNDEF size_t FcNN_Layer_Input_memorySize(FcNN_Input_Config_t* pConfig);
FCNNDEF size_t FcNN_Layer_Input(FcNN_Input_t* pInput, float* pData, FcNN_Input_Config_t* pConfig);

FCNNDEF size_t FcNN_Layer_Input(FcNN_Input_t* pInput, float* pData, FcNN_Input_Config_t* pConfig) {

    size_t mOffset, j;
    pInput->mNextLayer  = pConfig->mNextLayer;
    pInput->mTypeLayer  = NN_INPUT;
    pInput->mForward    = FcNN_Input_forward;
    pInput->mBackward   = FcNN_Input_backward;
    pInput->mUpdate     = FcNN_Input_update;
    pInput->mActivation = FcNN_activation_linear;
    mOffset               = 0;
    pInput->mOutput     = pData + mOffset;
    mOffset               += pConfig->mOutputLength;
    pInput->mError      = pData + mOffset;
    mOffset               += pConfig->mOutputLength;
    pInput->mInputLength    = pConfig->mInputLength;
    pInput->mOutputLength   = pConfig->mOutputLength;

    return mOffset * sizeof(float);
}

FCNNDEF size_t FcNN_Layer_Input_memorySize(FcNN_Input_Config_t* pConfig){
    return 2 * pConfig->mInputLength * sizeof(float);
}

FCNNDEF void FcNN_Input_forward(FcNN_Input_t* pInput, FcNN_Layer_t* pPrev) {
    
    return;
}

FCNNDEF void FcNN_Input_backward(FcNN_Input_t* pInput, FcNN_Layer_t* pPrev, float learningRate) {
    return;
}
FCNNDEF void FcNN_Input_update(FcNN_Input_t* pInput) {
    return;
}


#endif //_FCUI_LAYER_INPUT_H_