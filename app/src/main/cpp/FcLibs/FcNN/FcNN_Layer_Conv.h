#ifndef _FCNN_LAYER_CONV_H_
#define _FCNN_LAYER_CONV_H_

#include "FcNN_Setting.h"

typedef struct _FcNN_Conv_Config_t {
    NN_LAYER_TYPE mTypeLayer;
    size_t mInputWidth;      // ширина входа (изображения)
    size_t mInputHeight;     // высота входа
    size_t mInputChannels;   // каналов входа
    size_t mOutputChannels;  // количество фильтров (выходных каналов)
    size_t mKernelSize;      // размер ядра (3 для 3x3)
    size_t mStride;          // шаг (обычно 1)
    FcNN_Layer_u* mNextLayer;
    FcNN_Layer_Activation_t mFunction; 
} FcNN_Conv_Config_t;

// Структура слоя
typedef struct _FcNN_Layer_Conv_t {
    FcNN_Layer_t mLayer; 

    size_t mInputWidth;
    size_t mInputHeight;
    size_t mInputChannels;
    size_t mOutputWidth;
    size_t mOutputHeight;
    size_t mOutputChannels;
    size_t mKernelSize;
    size_t mStride;

    float* mWeight;   
    float* mBias;    
    float* mOutput; 
    float* mError;    
    float* mDelta;     
    float* mInputPatch; 

    float (*mActivation)(float);
    float (*mGradient)(float);
    FcNN_Layer_Activation_t mFunction;
} FcNN_Layer_Conv_t;

FCNNDEF void FcNN_Conv_forward(FcNN_Layer_Conv_t* pConv, FcNN_Layer_t* pPrev);
FCNNDEF void FcNN_Conv_backward(FcNN_Layer_Conv_t* pConv, FcNN_Layer_t* pPrev, float learningRate);
FCNNDEF void FcNN_Conv_update(FcNN_Layer_Conv_t* pConv);

FCNNDEF size_t FcNN_Layer_Conv_memorySize(FcNN_Conv_Config_t* pConfig);
FCNNDEF size_t FcNN_Layer_Conv(FcNN_Layer_Conv_t* pConv, float* pData, FcNN_Conv_Config_t* pConfig);


FCNNDEF size_t FcNN_Layer_Conv_memorySize(FcNN_Conv_Config_t* pConfig) {
    size_t mSize = 0;
    size_t kW = pConfig->mKernelSize;
    size_t kH = pConfig->mKernelSize;
    size_t iC = pConfig->mInputChannels;
    size_t oC = pConfig->mOutputChannels;

    mSize += oC * iC * kW * kH * sizeof(float);
    mSize += oC * sizeof(float);
    size_t oW = (pConfig->mInputWidth - kW) / pConfig->mStride + 1;
    size_t oH = (pConfig->mInputHeight - kH) / pConfig->mStride + 1;
    mSize += oC * oW * oH * sizeof(float) * 3;

    return mSize;
}

FCNNDEF size_t FcNN_Layer_Conv(FcNN_Layer_Conv_t* pConv, float* pData, FcNN_Conv_Config_t* pConfig) {
    size_t mOffset = 0;

    pConv->mLayer.mTypeLayer = NN_CONV;
    pConv->mLayer.mForward = (void (*)(FcNN_Layer_u*, FcNN_Layer_u*))FcNN_Conv_forward;
    pConv->mLayer.mBackward = (void (*)(FcNN_Layer_u*, FcNN_Layer_u*, float))FcNN_Conv_backward;
    pConv->mLayer.mUpdate = (void (*)(FcNN_Layer_u*))FcNN_Conv_update;
    pConv->mLayer.mNextLayer = pConfig->mNextLayer;
    pConv->mLayer.mActivation = FcNN_getActivation(pConfig->mFunction);
    pConv->mLayer.mGradient = FcNN_getGradient(pConfig->mFunction);

    pConv->mInputWidth = pConfig->mInputWidth;
    pConv->mInputHeight = pConfig->mInputHeight;
    pConv->mInputChannels = pConfig->mInputChannels;
    pConv->mOutputChannels = pConfig->mOutputChannels;
    pConv->mKernelSize = pConfig->mKernelSize;
    pConv->mStride = pConfig->mStride;
    pConv->mFunction = pConfig->mFunction;

    size_t kW = pConfig->mKernelSize;
    size_t oW = (pConfig->mInputWidth - kW) / pConfig->mStride + 1;
    size_t oH = (pConfig->mInputHeight - kW) / pConfig->mStride + 1;
    pConv->mOutputWidth = oW;
    pConv->mOutputHeight = oH;

    size_t kWkH = kW * kW;
    size_t iC = pConfig->mInputChannels;
    size_t oC = pConfig->mOutputChannels;

    pConv->mWeight = pData + mOffset;
    mOffset += oC * iC * kWkH;
    pConv->mBias = pData + mOffset;
    mOffset += oC;
    pConv->mOutput = pData + mOffset;
    mOffset += oC * oW * oH;
    pConv->mError = pData + mOffset;
    mOffset += oC * oW * oH;
    pConv->mDelta = pData + mOffset;
    mOffset += oC * oW * oH;

    float scale = sqrtf(2.0f / (iC * kWkH));
    for (size_t oc = 0; oc < oC; oc++) {
        for (size_t ic = 0; ic < iC; ic++) {
            for (size_t kw = 0; kw < kW; kw++) {
                for (size_t kh = 0; kh < kW; kh++) {
                    size_t idx = oc * (iC * kWkH) + ic * (kWkH) + kw * kW + kh;
                    pConv->mWeight[idx] = (rand() / (float)RAND_MAX - 0.5f) * 2.0f * scale;
                }
            }
        }
    }
    for (size_t oc = 0; oc < oC; oc++)
        pConv->mBias[oc] = 0.0f;

    return mOffset * sizeof(float);
}

FCNNDEF void FcNN_Conv_forward(FcNN_Layer_Conv_t* pConv, FcNN_Layer_t* pPrev) {
    size_t iW = pConv->mInputWidth;
    size_t iH = pConv->mInputHeight;
    size_t iC = pConv->mInputChannels;
    size_t oC = pConv->mOutputChannels;
    size_t kW = pConv->mKernelSize;
    size_t oW = pConv->mOutputWidth;
    size_t oH = pConv->mOutputHeight;
    size_t stride = pConv->mStride;

    const float* input = pPrev ? pPrev->mOutput : pConv->mLayer.mOutput;
    float* output = pConv->mOutput;
    const float* weight = pConv->mWeight;
    const float* bias = pConv->mBias;
    float (*act)(float) = pConv->mLayer.mActivation;

    for (size_t oc = 0; oc < oC; oc++) {
        for (size_t y = 0; y < oH; y++) {
            for (size_t x = 0; x < oW; x++) {
                float sum = bias[oc];
                for (size_t ic = 0; ic < iC; ic++) {
                    for (size_t ky = 0; ky < kW; ky++) {
                        for (size_t kx = 0; kx < kW; kx++) {
                            size_t in_y = y * stride + ky;
                            size_t in_x = x * stride + kx;
                            if (in_y < iH && in_x < iW) {
                                size_t in_idx = (ic * iH + in_y) * iW + in_x;
                                size_t w_idx = (oc * (iC * kW * kW) + ic * (kW * kW) + ky * kW + kx);
                                sum += input[in_idx] * weight[w_idx];
                            }
                        }
                    }
                }
                size_t out_idx = (oc * oH + y) * oW + x;
                output[out_idx] = act(sum);
            }
        }
    }
}

FCNNDEF void FcNN_Conv_backward(FcNN_Layer_Conv_t* pConv, FcNN_Layer_t* pPrev, float learningRate) {
     size_t iW = pConv->mInputWidth;
    size_t iH = pConv->mInputHeight;
    size_t iC = pConv->mInputChannels;
    size_t oC = pConv->mOutputChannels;
    size_t kW = pConv->mKernelSize;
    size_t oW = pConv->mOutputWidth;
    size_t oH = pConv->mOutputHeight;
    size_t stride = pConv->mStride;

    const float* input = pPrev ? pPrev->mOutput : pConv->mLayer.mOutput;
    float* output = pConv->mOutput;
    float* error = pConv->mError;
    float* delta = pConv->mDelta;
    float* weight = pConv->mWeight;
    float* bias = pConv->mBias;
    float (*grad)(float) = pConv->mLayer.mGradient;

    size_t oSize = oW * oH;

    for (size_t oc = 0; oc < oC; oc++) {
        for (size_t oy = 0; oy < oH; oy++) {
            for (size_t ox = 0; ox < oW; ox++) {
                size_t idx = (oc * oH + oy) * oW + ox;
                delta[idx] = error[idx] * grad(output[idx]);
            }
        }
    }

    for (size_t oc = 0; oc < oC; oc++) {
        float sum_bias = 0.0f;
        for (size_t oy = 0; oy < oH; oy++) {
            for (size_t ox = 0; ox < oW; ox++) {
                sum_bias += delta[(oc * oH + oy) * oW + ox];
            }
        }
        bias[oc] += learningRate * sum_bias;
    }

    if (pPrev && pPrev->mError) {
        memset(pPrev->mError, 0, iC * iH * iW * sizeof(float));

        for (size_t oc = 0; oc < oC; oc++) {
            for (size_t oy = 0; oy < oH; oy++) {
                for (size_t ox = 0; ox < oW; ox++) {
                    float d = delta[(oc * oH + oy) * oW + ox];
                    for (size_t ic = 0; ic < iC; ic++) {
                        for (size_t ky = 0; ky < kW; ky++) {
                            for (size_t kx = 0; kx < kW; kx++) {
                                size_t in_y = oy * stride + ky;
                                size_t in_x = ox * stride + kx;
                                if (in_y < iH && in_x < iW) {
                                    size_t in_idx = (ic * iH + in_y) * iW + in_x;
                                    size_t w_idx = (oc * (iC * kW * kW) + ic * (kW * kW) + ky * kW + kx);

                                    weight[w_idx] += learningRate * input[in_idx] * d;
                                    pPrev->mError[in_idx] += weight[w_idx] * d; 
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

FCNNDEF void FcNN_Conv_update(FcNN_Layer_Conv_t* pConv) {

}

#endif // _FCNN_LAYER_CONV_H_