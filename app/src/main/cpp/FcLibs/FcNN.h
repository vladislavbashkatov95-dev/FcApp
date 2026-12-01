#ifndef _FCNN_H_
#define _FCNN_H_

#include "FcNN/FcNN_Error.h"
#include "FcNN/FcNN_Setting.h"
#include "FcNN/FcNN_Memory.h"
#include "FcNN/FcNN_Layer.h"
#include "FcNN/FcNN_Config.h"

#ifdef DEBUG
    #define FcNNDbgPrint(...)    printf(__VA_ARGS__)
    #define FcNNDbgAssert(expr)  do { if (!(expr)) { fprintf(stderr, "Assertion failed: %s at %s:%d\n", #expr, __FILE__, __LINE__); exit(EXIT_FAILURE); } } while(0)
#else
    #define FcNNDbgPrint(...)    ((void)0)
    #define FcNNDbgAssert(expr)  ((void)0)
#endif

#ifdef FCNN_CHECK_NAN
    #include <math.h>
    #define FcNNDbgCheckNaN(x, name) do { \
        if (isnan(x)) { \
            fprintf(stderr, "NaN detected in %s at %s:%d\n", name, __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
        if (isinf(x)) { \
            fprintf(stderr, "INF detected in %s at %s:%d\n", name, __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
    } while(0)
#else
    #define FcNNDbgCheckNaN(x, name) ((void)0)
#endif

typedef struct _FcNN_Output_t {
	size_t mWidth;
	size_t mHeight;
	float* mData;
}FcNN_Output_t;

typedef struct FcNN_Train_Config_t {
	float* mTrainData;
	float* mTargetData;
	size_t mLengthInput;
	size_t mLengthOutput;
	size_t mNumberTrain;
	size_t mNumberEpoche;
}FcNN_Train_Config_t;

typedef struct _FcNN_t {
	size_t              mNumberLayers;
	FcNN_Layer_u*		mLayer;
	float				mLearningRate;
	uint8_t             mData[1];
}FcNN_t;

#include "FcNN/FcNN_MemorySize.h"

FCNNDEF FcError_t FcNN(FcNN_t** pNN, FcNN_Config_t* pConfig);
FCNNDEF FcError_t FcNN_init(FcNN_t** pNN, FcNN_MemorySize_t* pMemorySize, FcNN_Config_t* pConfig);
FCNNDEF void FcNN_print(FcNN_t* pNN);
FCNNDEF float* FcNN_forward(FcNN_t* pNN, float* pInput, size_t mInputLength);
FCNNDEF float FcNN_train(FcNN_t* pNN, FcNN_Train_Config_t* pConfig);
FCNNDEF void FcNN_backward(FcNN_t* pNN);
FCNNDEF FcError_t FcNN_free(FcNN_t** pNN);
FCNNDEF FcError_t FcNN_save(FcNN_t* pNN, const char* filename);
FCNNDEF FcError_t FcNN_load(FcNN_t** pNN, const char* filename, FcNN_Config_t* pConfig);

#define min(a, b) (((a) < (b)) ? (a) : (b))

FCNNDEF FcError_t FcNN(FcNN_t** pNN, FcNN_Config_t* pConfig) {
	FcError_t mError;
	FcNN_MemorySize_t mSize;

	mError = FCNN_ERROR_NOERROR;

	FCNNSAFECALL(mError, (pNN && pConfig), FCNN_ERROR_PARAMETERS);

	mSize = FcNN_MemorySize(pConfig);

	FCNNSAFECALLF(mError, FcNN_init(pNN, &mSize, pConfig));

gError:
	return mError;
}

FCNNDEF FcError_t FcNN_init(FcNN_t** pNN, FcNN_MemorySize_t* pMemorySize, FcNN_Config_t* pConfig) {
	FcError_t mError;
	size_t i, j, mOffsetData;
	mError = FCNN_ERROR_NOERROR;
	FCNNSAFECALL(mError, (pNN && pMemorySize && pConfig), FCNN_ERROR_PARAMETERS);

	*pNN = (FcNN_t*)calloc(1, pMemorySize->mSize);
	
	FCNNSAFECALL(mError, *pNN, FCNN_ERROR_OOM);

	mOffsetData = 0;

	(*pNN)->mLayer = (FcNN_Layer_u*)((*pNN)->mData + mOffsetData);

	mOffsetData += pConfig->mNumberLayers * sizeof(FcNN_Layer_u);

	
	for (i = 0; i < pConfig->mNumberLayers; i++) {
		switch (pConfig->mLayers[i].mConv.mTypeLayer) { 
			case NN_NONE:
				break;
			case NN_INPUT:
				pConfig->mLayers[i].mInput.mNextLayer = i + 1 == pConfig->mNumberLayers ? NULL : &(*pNN)->mLayer[i + 1];
				mOffsetData += FcNN_Layer_Input(&(*pNN)->mLayer[i].mInput, (float*)((*pNN)->mData + mOffsetData), &pConfig->mLayers[i].mInput);
				break;
			case NN_CONNECTED:
				pConfig->mLayers[i].mConnected.mNextLayer = i + 1 == pConfig->mNumberLayers ? NULL : &(*pNN)->mLayer[i + 1];
				mOffsetData += FcNN_Layer_Connected(&(*pNN)->mLayer[i].mConnected, (float*)((*pNN)->mData + mOffsetData), &pConfig->mLayers[i].mConnected);
				break;
			case NN_CONV: 
				pConfig->mLayers[i].mConv.mNextLayer = i + 1 == pConfig->mNumberLayers ? NULL : &(*pNN)->mLayer[i + 1];
				mOffsetData += FcNN_Layer_Conv(&(*pNN)->mLayer[i].mConv, (float*)((*pNN)->mData + mOffsetData), &pConfig->mLayers[i].mConv);
				break;
		}
	}
	(*pNN)->mNumberLayers = pConfig->mNumberLayers;
	(*pNN)->mLearningRate = pConfig->mLearningRate;

gError:
	return mError;
}

FCNNDEF float* FcNN_forward(FcNN_t* pNN, float* pInput, size_t mInputLength) {
	size_t i;
	if (!pNN) return NULL;

#ifdef FCNN_CHECK_NAN
    for (size_t k = 0; k < mInputLength; k++) {
        FcNNDbgCheckNaN(pInput[k], "pInput[k]");
    }
#endif
	if (pNN->mNumberLayers) {
		mInputLength = min(mInputLength, pNN->mLayer->mInput.mOutputLength);
		for (i = 0; i < mInputLength; i++)
			pNN->mLayer[0].mInput.mOutput[i] = pInput[i];
		for (i = 0; i < pNN->mNumberLayers; i++) {
			pNN->mLayer[i].mLayer.mForward(&pNN->mLayer[i], i == 0 ? NULL : &pNN->mLayer[i-1]);
		}
		return pNN->mLayer[i - 1].mLayer.mOutput;
	}
	return NULL;
}

FCNNDEF void FcNN_backward(FcNN_t* pNN) {
	size_t i;
    if (pNN->mNumberLayers <= 1) 
		return;
    for (i = pNN->mNumberLayers - 1; i > 0; i--) {
        pNN->mLayer[i].mLayer.mBackward(&pNN->mLayer[i], &pNN->mLayer[i-1], pNN->mLearningRate);
    }
}

FCNNDEF float FcNN_train(FcNN_t* pNN, FcNN_Train_Config_t* pConfig) {
    size_t e, i, j;
    size_t totalSamples;
    float* mOutput;
    float* mTargets;
    float* mTarget;
    float* mError;
    float mDiff, mAccuracy = 0.0f;

    if (!pNN || !pConfig || pNN->mNumberLayers == 0) 
        goto gError;

    mTargets = pConfig->mTargetData;
    mError = pNN->mLayer[pNN->mNumberLayers - 1].mLayer.mError;

    for (e = 0; e < pConfig->mNumberEpoche; e++) {
        for (i = 0; i < pConfig->mNumberTrain; i++) {
            mOutput = FcNN_forward(pNN, &pConfig->mTrainData[i * pConfig->mLengthInput], pConfig->mLengthInput);
            mTarget = mTargets + i * pConfig->mLengthOutput;

            if (!mOutput) goto gError;

            for (j = 0; j < pConfig->mLengthOutput; j++) {
                mDiff = mTarget[j] - mOutput[j];
                mError[j] = mDiff;
                mAccuracy += mDiff * mDiff;
#ifdef FCNN_CHECK_NAN
                FcNNDbgCheckNaN(mOutput[j], "mOutput[j]");
                FcNNDbgCheckNaN(mError[j], "mError[j]");
#endif
            }
            FcNN_backward(pNN);
        }
    }
    totalSamples = pConfig->mNumberEpoche * pConfig->mNumberTrain;
    if (totalSamples == 0) {
#ifdef DEBUG
        printf("Total Error: 0.000000 (no samples)\n");
#endif
        return 0.0f;
    }

#ifdef DEBUG
    printf("Total Error: %f\n", mAccuracy / (float)totalSamples);
#endif

gError:
    return mAccuracy; 
}

FCNNDEF FcError_t FcNN_free(FcNN_t** pNN) {
	FcError_t mError = FCNN_ERROR_NOERROR;
	FCNNSAFECALL(mError, (pNN), FCNN_ERROR_PARAMETERS);

	free(*pNN);
	*pNN = NULL;
gError:
	return mError;
}


//FCNNDEF void FcNN_print(FcNN_t* pNN) {
//    if (!pNN) {
//        fprintf(stderr, "[FcNN_print] Error: pNN == NULL\n");
//        return;
//    }
//    const char* actNames[] = {
//        [NN_LOGISTIC] = "Logistic",
//        [NN_RELU] = "ReLU",
//        [NN_RELIE] = "Relie",
//        [NN_LINEAR] = "Linear",
//        [NN_RAMP] = "Ramp",
//        [NN_TANH] = "tanh",
//        [NN_PLSE] = "PLSE",
//        [NN_LEAKY] = "Leaky",
//        [NN_ELU] = "ELU",
//        [NN_LOGGY] = "Loggy",
//        [NN_STAIR] = "Stair",
//        [NN_HARDTAN] = "HardTan",
//        [NN_LHTAN] = "LHTan",
//        [NN_SELU] = "SELU"
//    };
//
//    for (size_t i = 0; i < pNN->mNumberLayers; i++) {
//        FcNN_Layer_t* base = &pNN->mLayer[i].mLayer;
//
//        switch (base->mTypeLayer) {
//        case NN_INPUT:
//            printf("Input Layer: %zu → %zu\n",
//                base->mInputLength,
//                base->mOutputLength);
//            break;
//
//        case NN_CONNECTED: {
//            FcNN_Layer_Connected_t* conn = &pNN->mLayer[i].mConnected;
//            const char* actName = FCNN_GET_ACT_NAME(conn->mFunction, actNames);
//
//            printf("\nConnected Layer: %zu → %zu, Activation: %s\n",
//                base->mInputLength,
//                base->mOutputLength,
//                actName);
//
//            printf("  Weights (%zu×%zu):\n", base->mInputLength, base->mOutputLength);
//            for (size_t j = 0; j < base->mOutputLength; j++) {
//                printf("    ");
//                for (size_t k = 0; k < base->mInputLength; k++) {
//                    printf("% .4f ", conn->mWeight[j * base->mInputLength + k]);
//                }
//                printf("\n");
//            }
//
//            printf("  Biases: ");
//            for (size_t j = 0; j < base->mOutputLength; j++) {
//                printf("% .4f ", conn->mBias[j]);
//            }
//            printf("\n");
//            break;
//        }
//
//        case NN_CONV: {
//            FcNN_Layer_Conv_t* conv = &pNN->mLayer[i].mConv;
//            const char* actName = FCNN_GET_ACT_NAME(conv->mFunction, actNames);
//            printf("\nConv Layer: %zux%zux%zu → %zux%zux%zu (kernel=%zux%zu, stride=%zu), Activation: %s\n",
//                conv->mInputWidth,
//                conv->mInputHeight,
//                conv->mInputChannels,
//                conv->mOutputWidth,
//                conv->mOutputHeight,
//                conv->mOutputChannels,
//                conv->mKernelSize,
//                conv->mKernelSize,
//                conv->mStride,
//                actName);
//            break;
//        }
//
//        case NN_NONE:
//            break;
//        }
//    }
//}

FCNNDEF FcError_t FcNN_save(FcNN_t* pNN, const char* filename) {
    #ifdef DEBUG
    if (!pNN || !filename) {
        fprintf(stderr, "[FcNN_save] Error: invalid parameters\n");
        return FCNN_ERROR_PARAMETERS;
    }
    FcNNDbgPrint("[FcNN_save] Saving model to '%s'...\n", filename);
#endif

    FILE* f = fopen(filename, "wb");
    if (!f) {
#ifdef DEBUG
        fprintf(stderr, "[FcNN_save] Error: cannot open file '%s'\n", filename);
#endif
        return FCNN_ERROR_FILE_NOT_FOUND;
    }

    if (fwrite(&pNN->mNumberLayers, sizeof(size_t), 1, f) != 1) goto saveError;

    for (size_t i = 0; i < pNN->mNumberLayers; i++) {
        FcNN_Layer_u* mLayer = &pNN->mLayer[i];

        if (fwrite(&mLayer->mLayer.mTypeLayer, sizeof(NN_LAYER_TYPE), 1, f) != 1) goto saveError;

        switch (mLayer->mLayer.mTypeLayer) {
            case NN_INPUT: {
                FcNN_Input_t* in = &mLayer->mInput;
                fwrite(&in->mInputLength, sizeof(size_t), 1, f);
                fwrite(&in->mOutputLength, sizeof(size_t), 1, f);
                break;
            }

            case NN_CONNECTED: {
                FcNN_Layer_Connected_t* conn = &mLayer->mConnected;

                fwrite(&conn->mInputLength, sizeof(size_t), 1, f);
                fwrite(&conn->mOutputLength, sizeof(size_t), 1, f);
                fwrite(&conn->mFunction, sizeof(FcNN_Layer_Activation_t), 1, f);

                size_t wCount = conn->mInputLength * conn->mOutputLength;
                fwrite(conn->mWeight, sizeof(float), wCount, f);
                fwrite(conn->mBias, sizeof(float), conn->mOutputLength, f);
                break;
            }

            case NN_CONV: {
                FcNN_Layer_Conv_t* conv = &mLayer->mConv;
                fwrite(&conv->mInputWidth, sizeof(size_t), 1, f);
                fwrite(&conv->mInputHeight, sizeof(size_t), 1, f);
                fwrite(&conv->mInputChannels, sizeof(size_t), 1, f);
                fwrite(&conv->mOutputChannels, sizeof(size_t), 1, f);
                fwrite(&conv->mKernelSize, sizeof(size_t), 1, f);
                fwrite(&conv->mStride, sizeof(size_t), 1, f);
                fwrite(&conv->mFunction, sizeof(FcNN_Layer_Activation_t), 1, f);

                size_t kW = conv->mKernelSize;
                size_t wCount = conv->mOutputChannels * conv->mInputChannels * kW * kW;
                fwrite(conv->mWeight, sizeof(float), wCount, f);
                fwrite(conv->mBias, sizeof(float), conv->mOutputChannels, f);
                break;
            }

            default:
                goto saveError;
        }
    }

    fclose(f);

#ifdef DEBUG
    FcNNDbgPrint("[FcNN_save] Model saved successfully.\n");
#endif

    return FCNN_ERROR_NOERROR;

saveError:
    fclose(f);
    return FCNN_ERROR_PARAMETERS;
}

FCNNDEF FcError_t FcNN_load(FcNN_t** pNN, const char* filename, FcNN_Config_t* pConfig) {
    size_t mInputWidth, mInputLength;
    size_t mInputHeight, mOutputLength;
    size_t mInputChannels, mStride;
    size_t mOutputChannels, wCount;
    size_t mKernelSize, mLoadedLayers;
    FcNN_Layer_Activation_t mActivation;
    FcNN_Config_t loadedConfig;
    NN_LAYER_TYPE type;
    FcError_t mError;
    FcNN_t* nn = NULL;
    FILE* f = NULL;
    if (!pNN || !filename || !pConfig) return FCNN_ERROR_PARAMETERS;
    memset(&loadedConfig, 0, sizeof(FcNN_Config_t));

    f = fopen(filename, "rb");
    if (!f) return FCNN_ERROR_FILE_NOT_FOUND;

    mLoadedLayers = 0;
    if (fread(&mLoadedLayers, sizeof(size_t), 1, f) != 1) {
        fprintf(stderr, "FcNN_load: failed to read number of layers\n");
        goto gError;
    }

    

    for (size_t i = 0; i < mLoadedLayers; i++) {
        if (fread(&type, sizeof(NN_LAYER_TYPE), 1, f) != 1) {
            fprintf(stderr, "FcNN_load: failed to read layer type at index %zu\n", i);
            goto gError;
        }

        switch (type) {
            case NN_INPUT: {
                if (fread(&mInputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mOutputLength, sizeof(size_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read input layer %zu metadata\n", i);
                    goto gError;
                }
                FcNN_Config(&loadedConfig, 0.001f, mInputLength, 1);
                break;
            }

            case NN_CONNECTED: {
                if (fread(&mInputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mOutputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mActivation, sizeof(FcNN_Layer_Activation_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read connected layer %zu metadata\n", i);
                    goto gError;
                }
                FcNN_Config_pushConnected(&loadedConfig, mOutputLength, mActivation);
                
                wCount = mInputLength * mOutputLength;
                if (fseek(f, wCount * sizeof(float) + mOutputLength * sizeof(float), SEEK_CUR) != 0) {
                    fprintf(stderr, "Failed to skip weights for layer %zu\n", i);
                    goto gError;
                }
                break;
            }

            case NN_CONV: {
                if (fread(&mInputWidth, sizeof(size_t), 1, f) != 1 ||
                    fread(&mInputHeight, sizeof(size_t), 1, f) != 1 ||
                    fread(&mInputChannels, sizeof(size_t), 1, f) != 1 ||
                    fread(&mOutputChannels, sizeof(size_t), 1, f) != 1 ||
                    fread(&mKernelSize, sizeof(size_t), 1, f) != 1 ||
                    fread(&mStride, sizeof(size_t), 1, f) != 1 ||
                    fread(&mActivation, sizeof(FcNN_Layer_Activation_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read conv layer %zu metadata\n", i);
                    goto gError;
                }
                FcNN_Config_pushConv(&loadedConfig, mInputWidth, mInputHeight, mInputChannels, mOutputChannels, mKernelSize, mActivation);

                wCount = mOutputChannels * mInputChannels * mKernelSize * mKernelSize;

                if (fseek(f, wCount * sizeof(float) + mOutputChannels * sizeof(float), SEEK_CUR) != 0) {
                    fprintf(stderr, "Failed to skip weights for layer %zu\n", i);
                    goto gError;
                }
                break;
            }

            default:
                fprintf(stderr, "FcNN_load: unknown layer type %d at index %zu\n", type, i);
                goto gError;
        }
    }

    mError = FcNN(&nn, &loadedConfig);
    if (mError != FCNN_ERROR_NOERROR || !nn) goto gError;

    rewind(f);
    if (fread(&mLoadedLayers, sizeof(size_t), 1, f) != 1) {
        fprintf(stderr, "FcNN_load: failed to re-read number of layers\n");
        goto gError;
    }

    for (size_t i = 0; i < mLoadedLayers; i++) {
        if (fread(&type, sizeof(NN_LAYER_TYPE), 1, f) != 1) {
            fprintf(stderr, "FcNN_load: failed to read layer type at index %zu\n", i);
            goto gError;
        }

        switch (type) {
            case NN_INPUT: {
                if (fread(&mInputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mOutputLength, sizeof(size_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read input layer %zu dims\n", i);
                    goto gError;
                }
                break;
            }

            case NN_CONNECTED: {
                FcNN_Layer_Connected_t* conn = &nn->mLayer[i].mConnected;

                if (fread(&mInputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mOutputLength, sizeof(size_t), 1, f) != 1 ||
                    fread(&mActivation, sizeof(FcNN_Layer_Activation_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read metadata for connected layer %zu\n", i);
                    goto gError;
                }

                if (mInputLength != conn->mInputLength || mOutputLength != conn->mOutputLength) {
                    fprintf(stderr, "FcNN_load: connected layer %zu size mismatch: saved=%zux%zu vs loaded=%zux%zu\n",
                        i, mInputLength, mOutputLength, conn->mInputLength, conn->mOutputLength);
                    goto gError;
                }

                wCount = mInputLength * mOutputLength;
                if (fread(conn->mWeight, sizeof(float), wCount, f) != wCount ||
                    fread(conn->mBias, sizeof(float), mOutputLength, f) != mOutputLength) {
                    fprintf(stderr, "FcNN_load: failed to read weights for connected layer %zu\n", i);
                    goto gError;
                }
                break;
            }

            case NN_CONV: {
                FcNN_Layer_Conv_t* conv = &nn->mLayer[i].mConv;
                size_t kW, oC, iC;

                if (fread(&conv->mInputWidth, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mInputHeight, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mInputChannels, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mOutputChannels, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mKernelSize, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mStride, sizeof(size_t), 1, f) != 1 ||
                    fread(&conv->mFunction, sizeof(FcNN_Layer_Activation_t), 1, f) != 1) {
                    fprintf(stderr, "FcNN_load: failed to read conv metadata for layer %zu\n", i);
                    goto gError;
                }

                iC = conv->mInputChannels;
                oC = conv->mOutputChannels;
                kW = conv->mKernelSize;

                wCount = oC * iC * kW * kW;
                if (fread(conv->mWeight, sizeof(float), wCount, f) != wCount ||
                    fread(conv->mBias, sizeof(float), oC, f) != oC) {
                    fprintf(stderr, "FcNN_load: failed to read conv weights for layer %zu\n", i);
                    goto gError;
                }
                break;
            }

            default:
                fprintf(stderr, "FcNN_load: unknown layer type %d at index %zu\n", type, i);
                goto gError;
        }
    }

    fclose(f);
    FcNN_Config_free(&loadedConfig);
    *pNN = nn;
    return FCNN_ERROR_NOERROR;

gError:
    FcNN_Config_free(&loadedConfig);
    if (f) fclose(f);
    return FCNN_ERROR_PARAMETERS;
}

#endif //_FCNN_H_