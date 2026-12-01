#ifndef _FCUI_MEMORY_H_
#define _FCUI_MEMORY_H_

#include "FcUI_Setting.h"
#include "FcUI_Error.h"

typedef struct _FcUI_Memory_t {
	size_t		mSize;
	size_t		mSizePadding;
	uint8_t		mData[sizeof(double)];

}FcUI_Memory_t;

FCUIDEF FcError_t	FcUI_Memory(FcUI_Memory_t** pMemory, size_t mSize, size_t mSizePaddingNULL);
FCUIDEF FcError_t	FcUI_Memory_setData(FcUI_Memory_t* pMemory, size_t dataOffset, uint8_t* pData, size_t dataSize);
FCUIDEF uint8_t*		FcUI_Memory_getData(FcUI_Memory_t* pMemory, size_t dataOffset, size_t dataSize);
FCUIDEF size_t 			FcUI_Memory_getSize(FcUI_Memory_t* pMemory);
FCUIDEF FcError_t	FcUI_Memory_free(FcUI_Memory_t** pMemory);

FCUIDEF FcError_t FcUI_Memory(FcUI_Memory_t** pMemory, size_t mSize, size_t mSizePaddingNULL) {
	FcError_t mError;
	uint8_t* mData;
	size_t i;
	mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pMemory), FCUI_ERROR_PARAMETERS);

	if (mSize != 0) {
		size_t allocation_size = sizeof(FcUI_Memory_t) + mSize - sizeof(double) + mSizePaddingNULL;
		mData = (uint8_t*)realloc(*pMemory, allocation_size);
		if (mData) {
			*pMemory = (FcUI_Memory_t*)mData;
			(*pMemory)->mSize = mSize;
			(*pMemory)->mSizePadding = mSizePaddingNULL;
			for (i = mSize; i < mSize + mSizePaddingNULL; i++) {
				(*pMemory)->mData[i] = 0;
			}
		}
		FCUISAFECALL(mError, mData, FCUI_ERROR_OOM);
	}
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Memory_setData(FcUI_Memory_t* pMemory, size_t dataOffset, uint8_t* pData, size_t dataSize) {
	size_t i, j;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, pMemory, FCUI_ERROR_PARAMETERS);
	dataSize = min(dataOffset + dataSize, pMemory->mSize);
	for (i = dataOffset, j = 0; i < dataSize; i++, j++) {
		pMemory->mData[i] = pData[j];
	}
gError:
	return mError;
}

FCUIDEF uint8_t* FcUI_Memory_getData(FcUI_Memory_t* pMemory, size_t dataOffset, size_t dataSize) {
	uint8_t* mPointer;
	mPointer = NULL;
	if (pMemory) 
		mPointer = pMemory->mSize < dataOffset + dataSize ? NULL : pMemory->mData + dataOffset;
	return mPointer;
}

FCUIDEF FcError_t FcUI_Memory_free(FcUI_Memory_t** pMemory) {
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, pMemory, FCUI_ERROR_PARAMETERS);
	if (*pMemory != NULL) {
		free(*pMemory);
		*pMemory = NULL;
	}
gError:
	return mError;
}

FCUIDEF size_t 			FcUI_Memory_getSize(FcUI_Memory_t* pMemory){
	return pMemory ? pMemory->mSize : 0;
}

#endif //_FCUI_MEMORY_H_