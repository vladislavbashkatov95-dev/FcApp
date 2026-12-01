#ifndef _FCGL_BUFFER_ARRAY_VBO_H_
#define _FCGL_BUFFER_ARRAY_VBO_H_


#include "FcGL_Buffer_Setting.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

#define FcGL_Buffer_VBO_v(n) \
typedef struct FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t) { \
    GLuint mID;                                   \
    GLuint mVertexIDs[n];                            \
    GLint mVertexVectorLength[n];                      \
    GLsizei mVertexStride[n];                        \
    GLintptr mVertexOffset[n];                       \
} FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t);               \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VBO_v, n, )(const FcPlatform_GL_t      *pPlatform_GL,                     \
                                                 FcGL_Program_t *pProgram,                                      \
                                                 FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t)             *pBuffer,      \
                                                 FcGL_Name(FcGL_Buffer_Array_setting_v, n, _t)     *pSetting) {   \
    GLuint i; \
    glGenBuffers(1, &pBuffer->mID);\
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID);\
    glBufferData(GL_ARRAY_BUFFER, pSetting->mSizeArray, pSetting->mArrayData, GL_STATIC_DRAW);\
    glBindBuffer(GL_ARRAY_BUFFER, 0);\
    for (i = 0; i < n; i++) {\
        pBuffer->mVertexIDs[i] = glGetAttribLocation(pProgram->mID, pSetting->mVertexAttrib[i]);\
        pBuffer->mVertexVectorLength[i] = pSetting->mVertexVectorLength[i];                 \
        pBuffer->mVertexStride[i] = pSetting->mVertexStride[i];                         \
        pBuffer->mVertexOffset[i] = pSetting->mVertexOffset[i];                         \
    }\
}

#define FcGL_Buffer_VBO_bind_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VBO_bind_v, n, )(const FcPlatform_GL_t *pPlatform_GL,       \
                            FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t) *pBuffer) {                 \
    GLuint i;                                                                           \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID);                                        \
    for (i = 0; i < n; i++)                                                             \
        glEnableVertexAttribArray(pBuffer->mVertexIDs[i]);                              \
    for (i = 0; i < n; i++)                                                             \
        glVertexAttribPointer(  pBuffer->mVertexIDs[i],                                 \
                                pBuffer->mVertexVectorLength[i], GL_FLOAT, GL_FALSE,      \
                                pBuffer->mVertexStride[i],                              \
                                (const void*)pBuffer->mVertexOffset[i]);                    \
}                                                                                               
#define FcGL_Buffer_VBO_copy_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VBO_copy_v, n, )(const FcPlatform_GL_t *pPlatform_GL,       \
                            FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t) *pBuffer,                   \
                        GLsizeiptr offset_VBO,\
                        GLsizeiptr size_VBO,\
                        const void* data_VBO) {                                             \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID);                                        \
    glBufferSubData(GL_ARRAY_BUFFER, offset_VBO, size_VBO, data_VBO);                                   \
}

#define FcGL_Buffer_VBO_free_v(n)                                                           \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VBO_free_v, n, )(const FcPlatform_GL_t *pPlatform_GL,       \
                            FcGL_Name(FcGL_Buffer_Array_VBO_v, n, _t) *pBuffer) {                 \
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                                   \
    glDeleteBuffers(1, &pBuffer->mID);                                                  \
    memset(pBuffer, 0, sizeof(*pBuffer));                                               \
}

FcGL_Buffer_VBO_v(1);
FcGL_Buffer_VBO_v(2);
FcGL_Buffer_VBO_v(3);
FcGL_Buffer_VBO_v(4);

FcGL_Buffer_VBO_bind_v(1);
FcGL_Buffer_VBO_bind_v(2);
FcGL_Buffer_VBO_bind_v(3);
FcGL_Buffer_VBO_bind_v(4);

FcGL_Buffer_VBO_copy_v(1);
FcGL_Buffer_VBO_copy_v(2);
FcGL_Buffer_VBO_copy_v(3);
FcGL_Buffer_VBO_copy_v(4);

FcGL_Buffer_VBO_free_v(1);
FcGL_Buffer_VBO_free_v(2);
FcGL_Buffer_VBO_free_v(3);
FcGL_Buffer_VBO_free_v(4);

#undef FcGL_Name
#undef FcGL_Buffer_VBO_v
#undef FcGL_Buffer_VBO_set_v
#undef FcGL_Buffer_VBO_bind_v
#undef FcGL_Buffer_VBO_copy_v
#undef FcGL_Buffer_VBO_free_v


#endif //_FCGL_BUFFER_ARRAY_VBO_H_