#ifndef _FCNN_MEMORYSIZE_H_
#define _FCNN_MEMORYSIZE_H_

#include "FcNN_Setting.h"
#include "FcNN_Config.h"

typedef struct _FcNN_MemorySize_t {
	size_t mSize;
	size_t mSizeStruct;
	size_t mLayerSize;
	size_t mOutputSize;
}FcNN_MemorySize_t;

FCNNDEF FcNN_MemorySize_t FcNN_MemorySize(const FcNN_Config_t* pConfig);

FCNNDEF FcNN_MemorySize_t FcNN_MemorySize(const FcNN_Config_t* pConfig) {
	size_t i;
	FcNN_MemorySize_t mSize = { 0, 0, 0, 0 };

	mSize.mSizeStruct = sizeof(FcNN_t);
	for (i = 0; i < pConfig->mNumberLayers; i++) {
		switch (pConfig->mLayers[i].mConv.mTypeLayer) { 
            case NN_NONE:
                break;
            case NN_INPUT:
                mSize.mSizeStruct += sizeof(FcNN_Layer_u);
                mSize.mLayerSize += FcNN_Layer_Input_memorySize(&pConfig->mLayers[i].mInput);
                break;
            case NN_CONNECTED:
                mSize.mSizeStruct += sizeof(FcNN_Layer_u);
                mSize.mLayerSize += FcNN_Layer_Connected_memorySize(&pConfig->mLayers[i].mConnected);
                break;
            case NN_CONV: 
                mSize.mSizeStruct += sizeof(FcNN_Layer_u);
                mSize.mLayerSize += FcNN_Layer_Conv_memorySize(&pConfig->mLayers[i].mConv);
                break;
		} 
	}
 	if (pConfig->mNumberLayers > 0) {
        switch (pConfig->mLayers[pConfig->mNumberLayers - 1].mConnected.mTypeLayer) {
            case NN_INPUT:
                mSize.mOutputSize = pConfig->mLayers[pConfig->mNumberLayers - 1].mInput.mOutputLength * sizeof(float);
                break;
            case NN_CONNECTED:
                mSize.mOutputSize = pConfig->mLayers[pConfig->mNumberLayers - 1].mConnected.mOutputLength * sizeof(float);
                break;
            case NN_CONV: {
                size_t kW = pConfig->mLayers[pConfig->mNumberLayers - 1].mConv.mKernelSize;
                size_t stride = pConfig->mLayers[pConfig->mNumberLayers - 1].mConv.mStride;
                size_t iW = pConfig->mLayers[pConfig->mNumberLayers - 1].mConv.mInputWidth;
                size_t iH = pConfig->mLayers[pConfig->mNumberLayers - 1].mConv.mInputHeight;
                size_t oW = (iW - kW) / stride + 1;
                size_t oH = (iH - kW) / stride + 1;
                mSize.mOutputSize = pConfig->mLayers[pConfig->mNumberLayers - 1].mConv.mOutputChannels * oW * oH * sizeof(float);
                break;
            }
            case NN_NONE:
                break;
        }
    }
	mSize.mSize = mSize.mSizeStruct + mSize.mLayerSize + mSize.mOutputSize;
	return mSize;
}
#endif //_FCNN_MEMORYSIZE_H_