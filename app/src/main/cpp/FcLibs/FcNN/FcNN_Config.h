#ifndef _FCNN_CONFIG_H_
#define _FCNN_CONFIG_H_

#include "FcNN_Layer.h"

typedef union FcNN_Config_Layers_t {
    FcNN_Input_Config_t         mInput;
    FcNN_Connected_Config_t     mConnected;
    FcNN_Conv_Config_t          mConv;
}FcNN_Config_Layers_t;


typedef struct _FcNN_Config_t{
    size_t                  mNumberLayers;
    FcNN_Config_Layers_t*   mLayers;
    FcNN_Memory_t*          mMemory;
    float                   mLearningRate;
}FcNN_Config_t;

FCNNDEF void FcNN_Config(FcNN_Config_t* pConfig, float learningRate, size_t mInputWidth, size_t mInputHeight);
FCNNDEF void FcNN_Config_pushConnected(FcNN_Config_t* pConfig, size_t inputLayer, FcNN_Layer_Activation_t typeFunction);
FCNNDEF void FcNN_Config_pushConv(FcNN_Config_t* pConfig, size_t inputWidth, size_t inputHeight, size_t inputChannels, size_t outputChannels, size_t kernelSize, FcNN_Layer_Activation_t typeFunction);
FCNNDEF void FcNN_Config_free(FcNN_Config_t* pConfig);


FCNNDEF void FcNN_Config(FcNN_Config_t* pConfig, float learningRate, size_t mInputWidth, size_t mInputHeight) {
    FcNN_Config_Layers_t mInput;

    memset(&mInput, 0, sizeof(mInput));

    mInput.mInput.mInputLength = mInputWidth * mInputHeight;
    mInput.mInput.mTypeLayer = NN_INPUT;
    mInput.mInput.mOutputLength = mInputWidth * mInputHeight;
    mInput.mInput.mNextLayer = NULL;

    pConfig->mNumberLayers = 0;
    pConfig->mMemory = FcNN_Memory();
    pConfig->mLayers = NULL;
    pConfig->mLearningRate = learningRate;
    
    pConfig->mMemory = FcNN_Memory_push(pConfig->mMemory, &mInput, sizeof(mInput));
    if (!pConfig->mMemory) goto gError;
    pConfig->mNumberLayers++;
    pConfig->mLayers = (FcNN_Config_Layers_t*)pConfig->mMemory->mData;
gError:
    return;
}

FCNNDEF void FcNN_Config_pushConnected(FcNN_Config_t* pConfig, size_t outputLayer, FcNN_Layer_Activation_t typeFunction) {
    size_t i;
    FcNN_Connected_Config_t mConnected;
    if (pConfig->mNumberLayers == 0) {
        goto gError;
    }
    else {
        i = pConfig->mNumberLayers - 1;
        switch (pConfig->mLayers[i].mConnected.mTypeLayer) {
            case NN_NONE:
                break;
            case NN_INPUT:
                mConnected.mInputLength = pConfig->mLayers[pConfig->mNumberLayers - 1].mInput.mOutputLength;
                break;
            case NN_CONNECTED:
                mConnected.mInputLength = pConfig->mLayers[pConfig->mNumberLayers - 1].mConnected.mOutputLength;
                break;
        }
    }
    mConnected.mTypeLayer = NN_CONNECTED;
    mConnected.mFunction = typeFunction;
    mConnected.mOutputLength = outputLayer;
    mConnected.mNextLayer = NULL;
    pConfig->mMemory = FcNN_Memory_push(pConfig->mMemory, &mConnected, sizeof(FcNN_Config_Layers_t));
    if (!pConfig->mMemory) goto gError;
    pConfig->mNumberLayers++;
    pConfig->mLayers = (FcNN_Config_Layers_t*)pConfig->mMemory->mData;

gError:
    return;
}


FCNNDEF void FcNN_Config_pushConv(FcNN_Config_t* pConfig, size_t inputWidth, size_t inputHeight, size_t inputChannels, size_t outputChannels, size_t kernelSize, FcNN_Layer_Activation_t typeFunction) {
    if (pConfig->mNumberLayers == 0) goto gError;

    FcNN_Conv_Config_t mConv;
    memset(&mConv, 0, sizeof(mConv));

    mConv.mTypeLayer = NN_CONV;
    mConv.mInputWidth = inputWidth;
    mConv.mInputHeight = inputHeight;
    mConv.mInputChannels = inputChannels;
    mConv.mOutputChannels = outputChannels;
    mConv.mKernelSize = kernelSize;
    mConv.mStride = 1; 
    mConv.mFunction = typeFunction;
    mConv.mNextLayer = NULL;

    pConfig->mMemory = FcNN_Memory_push(pConfig->mMemory, &mConv, sizeof(FcNN_Config_Layers_t));
    if (!pConfig->mMemory) goto gError;

    pConfig->mNumberLayers++;
    pConfig->mLayers = (FcNN_Config_Layers_t*)pConfig->mMemory->mData;

gError:
    return;
}

FCNNDEF void FcNN_Config_free(FcNN_Config_t* pConfig) {
    FcNN_Memory_free(pConfig->mMemory);
    memset(pConfig, 0, sizeof(*pConfig));
}

#endif //_FCNN_CONFIG_H_