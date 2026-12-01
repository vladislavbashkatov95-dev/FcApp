#ifndef _FCGL_BUFFER_ARRAY_VAO_H_
#define _FCGL_BUFFER_ARRAY_VAO_H_

#include "FcGL_Buffer_Setting.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

/* ============================================================================
 * 1. Инициализация буфера и создание объекта состояния VAO (C99)
 * ============================================================================ */
#define FcGL_Buffer_Array_VAO_v(n)                                                                                    \
typedef struct FcGL_Name(_FcGL_Buffer_Array_VAO_v, n, _t){                                                            \
     GLuint mID;                                                                                             \
     GLuint mVAO;                                                                                               \
} FcGL_Name(FcGL_Buffer_Array_VAO_v, n, _t);                                                                           \
\
FCDEF void FcGL_Name(FcGL_Buffer_Array_VAO_v, n,)(const FcPlatform_GL_t *pPlatform_GL,                           \
                                                 FcGL_Program_t *pProgram,                                      \
                                                 FcGL_Name(FcGL_Buffer_Array_VAO_v, n, _t) *pBuffer,                  \
                                                 FcGL_Name(FcGL_Buffer_Array_setting_v, n, _t) *pSetting) {       \
    if (!pPlatform_GL || !pProgram || !pBuffer || !pSetting) return; \
    \
    glGenBuffers(1, &pBuffer->mID);                                                                              \
    glGenVertexArrays(1, &pBuffer->mVAO);                                                                       \
    \
    glBindVertexArray(pBuffer->mVAO);                                                                           \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID);                                                             \
    \
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)pSetting->mSizeArray, pSetting->mArrayData, GL_DYNAMIC_DRAW);                  \
    \
    for (size_t i = 0; i < (size_t)(n); i++) {                                                                                   \
        GLint s0 = FcGL_Program_getAttribLocation(pPlatform_GL, pProgram, pSetting->mVertexAttrib[i]);                \
        \
        if (s0 >= 0) { \
            glEnableVertexAttribArray((GLuint)s0);                                                                          \
            glVertexAttribPointer((GLuint)s0, pSetting->mVertexVectorLength[i], GL_FLOAT, GL_FALSE,                           \
                                             pSetting->mVertexStride[i],                                            \
                                             (const void *)pSetting->mVertexOffset[i]);                                  \
        } \
    }                                                                                                           \
    \
    glBindVertexArray(0);                                                                                       \
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                                                           \
}

#define FcGL_Buffer_Array_bind_v(n)                                       \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VAO_bind_v, n, )(                    \
        const FcPlatform_GL_t* pPlatform_GL,                        \
        FcGL_Name(FcGL_Buffer_Array_VAO_v, n, _t)* pBuffer){              \
    if (pBuffer && pBuffer->mVAO != 0) { \
        glBindVertexArray(pBuffer->mVAO);                               \
    } \
}

#define FcGL_Buffer_Array_copy_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VAO_copy_v, n, )(\
        const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_Array_VAO_v, n, _t)* pBuffer, \
        GLsizeiptr offset_VBO,\
        GLsizeiptr size_VBO,\
        const void* data_VBO) \
{                                                                                       \
    if (pBuffer && pBuffer->mID != 0 && size_VBO > 0 && data_VBO) { \
        glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID);                                     \
        glBufferSubData(GL_ARRAY_BUFFER, offset_VBO, size_VBO, data_VBO);                   \
        glBindBuffer(GL_ARRAY_BUFFER, 0); \
    } \
}

#define FcGL_Buffer_Array_free_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_VAO_free_v, n, )(const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_Array_VAO_v, n, _t)* pBuffer){\
    if (!pBuffer) return; \
    \
    glBindVertexArray(0); \
    glBindBuffer(GL_ARRAY_BUFFER, 0);\
    \
    if (pBuffer->mID != 0) { \
        glDeleteBuffers(1, &pBuffer->mID); \
    } \
    if (pBuffer->mVAO != 0) { \
        glDeleteVertexArrays(1, &pBuffer->mVAO); \
    } \
    memset(pBuffer, 0, sizeof(*pBuffer));\
}

FcGL_Buffer_Array_VAO_v(1);
FcGL_Buffer_Array_VAO_v(2);
FcGL_Buffer_Array_VAO_v(3);
FcGL_Buffer_Array_VAO_v(4);

FcGL_Buffer_Array_bind_v(1);
FcGL_Buffer_Array_bind_v(2);
FcGL_Buffer_Array_bind_v(3);
FcGL_Buffer_Array_bind_v(4);

FcGL_Buffer_Array_copy_v(1);
FcGL_Buffer_Array_copy_v(2);
FcGL_Buffer_Array_copy_v(3);
FcGL_Buffer_Array_copy_v(4);

FcGL_Buffer_Array_free_v(1);
FcGL_Buffer_Array_free_v(2);
FcGL_Buffer_Array_free_v(3);
FcGL_Buffer_Array_free_v(4);

#undef FcGL_Name
#undef FcGL_Buffer_Array_v
#undef FcGL_Buffer_Array_bind_v
#undef FcGL_Buffer_Array_copy_v
#undef FcGL_Buffer_Array_free_v

#endif /* _FCGL_BUFFER_ARRAY_VAO_H_ */
