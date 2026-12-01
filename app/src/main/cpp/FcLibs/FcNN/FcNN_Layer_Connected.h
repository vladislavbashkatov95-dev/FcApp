#ifndef _FCNN_LAYER_CONNECTED_H_
#define _FCNN_LAYER_CONNECTED_H_

#include "FcNN_Setting.h"

typedef struct _FcNN_Connected_Config_t {
	NN_LAYER_TYPE                   mTypeLayer;
	size_t                          mInputLength;
	size_t                          mOutputLength;
	FcNN_Layer_u* mNextLayer;
	FcNN_Layer_Activation_t         mFunction;
}FcNN_Connected_Config_t;
typedef struct _FcNN_Layer_Connected_t FcNN_Layer_Connected_t;
typedef struct _FcNN_Layer_Connected_t {
	FcNN_Layer_u* mNextLayer;
	NN_LAYER_TYPE mTypeLayer;

	void (*mForward)(FcNN_Layer_Connected_t* mCurr, FcNN_Layer_t* pPrev);
	void (*mBackward)(FcNN_Layer_Connected_t* mCurr, FcNN_Layer_t* pPrev, float learningRate);
	void (*mUpdate)(FcNN_Layer_Connected_t* mCurr);

	float (*mActivation)(float);
	float (*mGradient)(float);
	float* mOutput;
	float* mError;
	size_t mInputLength;
	size_t mOutputLength;

	float* mWeight;
	float* mBias;
	float* mDelta;

	FcNN_Layer_Activation_t mFunction;
}FcNN_Layer_Connected_t;

FCNNDEF void FcNN_Connected_forward(FcNN_Layer_Connected_t* pConnected, FcNN_Layer_t* pPrev);
FCNNDEF void FcNN_Connected_backward(FcNN_Layer_Connected_t* pConnected, FcNN_Layer_t* pPrev, float learningRate);
FCNNDEF void FcNN_Connected_update(FcNN_Layer_Connected_t* pConnected);

FCNNDEF size_t FcNN_Layer_Connected(FcNN_Layer_Connected_t* pConnected, float* pData, FcNN_Connected_Config_t* pConfig) {
	size_t mOffset, j;
	pConnected->mNextLayer = pConfig->mNextLayer;
	pConnected->mTypeLayer = NN_CONNECTED;
	pConnected->mForward = FcNN_Connected_forward;
	pConnected->mBackward = FcNN_Connected_backward;
	pConnected->mUpdate = FcNN_Connected_update;

	pConnected->mActivation = FcNN_getActivation(pConfig->mFunction);
	pConnected->mGradient = FcNN_getGradient(pConfig->mFunction);

	pConnected->mInputLength = pConfig->mInputLength;
	pConnected->mOutputLength = pConfig->mOutputLength;
	pConnected->mFunction = pConfig->mFunction;

	mOffset = 0;

	pConnected->mWeight = pData + mOffset;
	mOffset += pConfig->mInputLength * pConfig->mOutputLength;
	pConnected->mDelta = pData + mOffset;
	mOffset += pConfig->mInputLength * pConfig->mOutputLength;

	pConnected->mOutput = pData + mOffset;
	mOffset += pConfig->mOutputLength;
	pConnected->mBias = pData + mOffset;
	mOffset += pConfig->mOutputLength;
	pConnected->mError = pData + mOffset;
	mOffset += pConfig->mOutputLength;

	printf("\nWeight\n");
	for (j = 0; j < pConfig->mInputLength * pConfig->mOutputLength; j++) {
		pConnected->mWeight[j] = 1.0f - (2.0f * (float)rand() / (float)RAND_MAX);
		printf("%f ", pConnected->mWeight[j]);
	}
	printf("\nBias\n");
	for (j = 0; j < pConfig->mOutputLength; j++) {
		pConnected->mBias[j] = 0.0f;
		printf("%f ", pConnected->mBias[j]);
	}

	return mOffset * sizeof(float);
}

FCNNDEF size_t FcNN_Layer_Connected_memorySize(FcNN_Connected_Config_t* pConfig) {
	size_t mSize = 0;
	mSize += pConfig->mOutputLength * pConfig->mInputLength * sizeof(float); //weight
	mSize += pConfig->mOutputLength * sizeof(float);                         //mBias
	mSize += pConfig->mOutputLength * sizeof(float);                         //output
	mSize += pConfig->mOutputLength * pConfig->mInputLength * sizeof(float); //mDelta
	mSize += pConfig->mOutputLength * sizeof(float);                         //mError
	return mSize;
}


FCNNDEF void FcNN_Connected_forward(FcNN_Layer_Connected_t* pConnected, FcNN_Layer_t* pPrev)
{
	static const size_t CACHE_BLOCK_SIZE = 16;

	const size_t mInputLength = pConnected->mInputLength;
	const size_t mOutputLength = pConnected->mOutputLength;

	const float* mInput = pPrev->mOutput;
	const float* mBias = pConnected->mBias;
	const float* mWeight = pConnected->mWeight;
	float* mOutput = pConnected->mOutput;
	float (* const mActivation)(float) = pConnected->mActivation;

	const size_t blocks_in = (mInputLength + CACHE_BLOCK_SIZE - 1) / CACHE_BLOCK_SIZE;
	const size_t blocks_out = (mOutputLength + CACHE_BLOCK_SIZE - 1) / CACHE_BLOCK_SIZE;

	for (size_t j = 0; j < mOutputLength; ++j) {
		mOutput[j] = mBias[j];
	}

	for (size_t block_j = 0; block_j < blocks_out; ++block_j) {
		const size_t start_j = block_j * CACHE_BLOCK_SIZE;
		const size_t end_j = (start_j + CACHE_BLOCK_SIZE < mOutputLength) ? start_j + CACHE_BLOCK_SIZE : mOutputLength;

		for (size_t block_i = 0; block_i < blocks_in; ++block_i) {
			const size_t start_i = block_i * CACHE_BLOCK_SIZE;
			const size_t end_i = (start_i + CACHE_BLOCK_SIZE < mInputLength) ? start_i + CACHE_BLOCK_SIZE : mInputLength;

			for (size_t j = start_j; j < end_j; ++j) {
				const float* mCurrentWeights = &mWeight[j * mInputLength];
				float mSum = 0.0f;

				for (size_t i = start_i; i < end_i; ++i) {
					mSum += mInput[i] * mCurrentWeights[i];
				}

				mOutput[j] += mSum; 
			}
		}
		for (size_t j = start_j; j < end_j; ++j) {
			mOutput[j] = mActivation(mOutput[j]);
		}
	}
}

FCNNDEF void FcNN_Connected_backward(FcNN_Layer_Connected_t* pConnected, FcNN_Layer_t* pPrev, float learningRate) {
    size_t i, j;
    size_t mInputLength = pConnected->mInputLength;
    size_t mOutputLength = pConnected->mOutputLength;

    for (i = 0; i < mOutputLength; i++) {
        pConnected->mDelta[i] = pConnected->mError[i] * pConnected->mGradient(pConnected->mOutput[i]);
    }

    if (pPrev && pPrev->mError) {
        memset(pPrev->mError, 0, mInputLength * sizeof(float));
    }

    for (i = 0; i < mInputLength; i++) {
        float mError = 0;
        for (j = 0; j < mOutputLength; j++) {
            mError += pConnected->mDelta[j] * pConnected->mWeight[j * mInputLength + i];
        }
        if (pPrev && pPrev->mError) {
            pPrev->mError[i] = mError;
        }
    }

    for (j = 0; j < mOutputLength; j++) {
        for (i = 0; i < mInputLength; i++) {
            pConnected->mWeight[j * mInputLength + i] += learningRate * pConnected->mDelta[j] * pPrev->mOutput[i];
        }
        pConnected->mBias[j] += learningRate * pConnected->mDelta[j];
    }
}

FCNNDEF void FcNN_Connected_update(FcNN_Layer_Connected_t* pConnected) {
	return;
}

#endif //_FCNN_LAYER_CONNECTED_H_