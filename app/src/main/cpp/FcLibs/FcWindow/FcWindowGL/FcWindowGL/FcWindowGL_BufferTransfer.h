#ifndef __FCWINDOWGL_BUFFERTRANSFER_H__
#define __FCWINDOWGL_BUFFERTRANSFER_H__

//#include "FcGL/FcGL.h"
#include "FcWindow/FcGL/FcGL.h"
#include "FcLibs/FcLibs_config.h"
#include "FcWindowGL.h"

typedef struct _FcGL_Buffer_transferCPU_t {
    FcPlatform_GL_t*    mPlatform_GL;
    GLsizeiptr          mOffset;
    GLsizeiptr          mSize;
    const void *        mData;
} FcGL_Buffer_transferCPU_t;

typedef union _FcGL_Buffer_VAO_t {
    FcGL_Buffer_VAO_v1_t mBuffer_v1;
    FcGL_Buffer_VAO_v2_t mBuffer_v2;
    FcGL_Buffer_VAO_v3_t mBuffer_v3;
    FcGL_Buffer_VAO_v4_t mBuffer_v4;
} FcGL_Buffer_VAO_t;

FCDEF FcError_t FcGL_Buffer_3_copy_cpu(FcWindowGL_t* pWindow,
                                       FcGL_Buffer_VAO_t *pBuffer,
                                       FcGL_Buffer_transferCPU_t* pInfo) {

//void FcGL_Buffer_VAO_copy(FcGL_Buffer_VAO_t *pBuffer, FcGL_Buffer_transferCPU_t *pInfo);

    FcWindowGL_Error_t mError;
    Fc_ProducerConsumerData_t mData;
    mData.id = e_FcGL_callFunction_fpp;
    mData.s0.v = FcGL_Buffer_copy;
    mData.s1.v = pBuffer;
    mData.s2.v = pInfo;
    mError = FcWindowGL_DrawQueue_push(&pWindow->mDrawQueue, &mData);
    return mError;
}





#endif //__FCWINDOWGL_BUFFERTRANSFER_H__
