#ifndef _FCNN_MEMORY_H_
#define _FCNN_MEMORY_H_

#include "FcNN_Setting.h"

typedef struct _FcNN_Memory_t{
    size_t      mSize;
    uint8_t     mData[1];
}FcNN_Memory_t;

FCNNDEF FcNN_Memory_t* FcNN_Memory();
FCNNDEF FcNN_Memory_t* FcNN_Memory_push(FcNN_Memory_t* pMemory, void* pData, size_t mSize);
FCNNDEF void           FcNN_Memory_free(FcNN_Memory_t* pMemory);


FCNNDEF FcNN_Memory_t* FcNN_Memory() {
    FcNN_Memory_t* mMemory = (FcNN_Memory_t*)malloc(sizeof(FcNN_Memory_t));
    if (mMemory){
        mMemory->mSize = 0;
    }
    return mMemory;
}

FCNNDEF FcNN_Memory_t* FcNN_Memory_push(FcNN_Memory_t* pMemory, void* pData, size_t mSize) {
    FcNN_Memory_t* mMemory = (FcNN_Memory_t*)realloc(pMemory, pMemory->mSize + mSize + sizeof(FcNN_Memory_t));
    if (mMemory) {
        memcpy(mMemory->mData + mMemory->mSize, pData, mSize);
        mMemory->mSize += mSize;
    }

    return mMemory;
}

FCNNDEF void FcNN_Memory_free(FcNN_Memory_t* pMemory) {
    free(pMemory);
}

#endif //_FCNN_MEMORY_H_