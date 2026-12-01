#ifndef _FCMEMORY_H_
#define _FCMEMORY_H_

#include <malloc.h>
#include <stdlib.h>
#include <string.h>


FCDEF void* FcMemory(size_t memorySize, size_t memoryAlign);
FCDEF void* FcMemory_realloc(void* ptr, size_t memorySize, size_t memoryAlign);
FCDEF void  FcMemory_free(void* pMemory);

FCDEF void* FcMemory(size_t memorySize, size_t memoryAlign) {
    uintptr_t mAlignPTR;
    size_t mAlignSize;
    void* mPTR;
    if (memoryAlign < 8) memoryAlign = 8;
    if (memoryAlign & (memoryAlign - 1)) return NULL; // не степень двойки

    mAlignSize = memoryAlign - 1 + sizeof(void*);
    if (memorySize > SIZE_MAX - mAlignSize) return NULL;

    mPTR = malloc(memorySize + mAlignSize);
    if (!mPTR) return NULL;

    mAlignPTR = (uintptr_t)mPTR + sizeof(void*);
    mAlignPTR = (mAlignPTR + memoryAlign - 1) & ~(memoryAlign - 1);
    ((void**)mAlignPTR)[-1] = mPTR;
    return (void*)mAlignPTR;
}

FCDEF void* FcMemory_realloc(void* ptr, size_t memorySize, size_t memoryAlign) {
    size_t mCopySize;
    void* mPtr;
    if (!ptr) return FcMemory(memorySize, memoryAlign);
    if (memorySize == 0) { FcMemory_free(ptr); return NULL; }

    size_t mOldSize = 0;
    void* mOldPtr = ((void**)ptr)[-1];

#ifdef _WIN32
    mOldSize = _msize(mOldPtr);
#elif defined(__linux__) || defined(__APPLE__)
    mOldSize = malloc_usable_size(mOldPtr);
#else
    mOldSize = 65536; 
#endif

    mPtr = FcMemory(memorySize, memoryAlign);
    if (!mPtr) return NULL;
    mCopySize = (memorySize < mOldSize) ? memorySize : mOldSize;
    memcpy(mPtr, ptr, mCopySize);
    FcMemory_free(ptr);
    return mPtr;
}

FCDEF void  FcMemory_free(void* pMemory) {
	if (pMemory) {
        free(((void**)pMemory)[-1]);
	}
}

#endif //_FCMEMORY_H_