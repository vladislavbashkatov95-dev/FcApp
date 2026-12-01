#ifndef FCWINDOW_FCGL_BUFFER_H
#define FCWINDOW_FCGL_BUFFER_H

#include "FcGL_Buffer_Setting.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

/* ============================================================================
 * 1. Макрос генерации структуры буфера и функции инициализации (C99)
 * ============================================================================ */
#define FcGL_Buffer_VBO_v(n) \
typedef struct FcGL_Name(FcGL_Buffer_VBO_v, n, _t) { \
    GLuint mID[2];                                   \
    GLuint mVertexIDs[n];                            \
    GLint mVertexVectorLength[n];                    \
    GLsizei mVertexStride[n];                        \
    GLintptr mVertexOffset[n];                       \
} FcGL_Name(FcGL_Buffer_VBO_v, n, _t);               \
\
FCDEF void FcGL_Name(FcGL_Buffer_VBO_v, n, )(const FcPlatform_GL_t      *pPlatform_GL, \
                                                 FcGL_Program_t *pProgram, \
                                                 FcGL_Name(FcGL_Buffer_VBO_v, n, _t)             *pBuffer, \
                                                 FcGL_Name(FcGL_Buffer_setting_v, n, _t)     *pSetting) { \
    if (!pPlatform_GL || !pProgram || !pBuffer || !pSetting) return; \
    \
    glGenBuffers(2, pBuffer->mID); \
    \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID[0]); \
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)pSetting->mSizeArray, pSetting->mArrayData, GL_DYNAMIC_DRAW); \
    \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pBuffer->mID[1]); \
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)pSetting->mSizeIndex, pSetting->mIndexData, GL_DYNAMIC_DRAW); \
    \
    glBindBuffer(GL_ARRAY_BUFFER, 0); \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); \
    \
    for (size_t i = 0; i < (size_t)(n); i++) { \
        GLint loc = glGetAttribLocation(pProgram->mID, pSetting->mVertexAttrib[i]); \
        pBuffer->mVertexIDs[i] = (loc >= 0) ? (GLuint)loc : 0xFFFFFFFF; \
        pBuffer->mVertexVectorLength[i] = pSetting->mVertexVectorLength[i]; \
        pBuffer->mVertexStride[i] = pSetting->mVertexStride[i]; \
        pBuffer->mVertexOffset[i] = pSetting->mVertexOffset[i]; \
    } \
}

#define FcGL_Buffer_VBO_bind_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_VBO_bind_v, n, )(const FcPlatform_GL_t *pPlatform_GL, \
                            FcGL_Name(FcGL_Buffer_VBO_v, n, _t) *pBuffer) { \
    if (!pPlatform_GL || !pBuffer) return; \
    \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID[0]); \
    \
    for (size_t i = 0; i < (size_t)(n); i++) { \
        if (pBuffer->mVertexIDs[i] != 0xFFFFFFFF) { \
            glEnableVertexAttribArray(pBuffer->mVertexIDs[i]); \
        } \
    } \
    \
    for (size_t i = 0; i < (size_t)(n); i++) { \
        if (pBuffer->mVertexIDs[i] != 0xFFFFFFFF) { \
            glVertexAttribPointer(pBuffer->mVertexIDs[i], \
                                  pBuffer->mVertexVectorLength[i], GL_FLOAT, GL_FALSE, \
                                  pBuffer->mVertexStride[i], \
                                  (const void*)pBuffer->mVertexOffset[i]); \
        } \
    } \
    \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pBuffer->mID[1]); \
}

#define FcGL_Buffer_VBO_copy_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_VBO_copy_v, n, )(const FcPlatform_GL_t *pPlatform_GL, \
                            FcGL_Name(FcGL_Buffer_VBO_v, n, _t) *pBuffer, \
                        GLsizeiptr offset_VBO, \
                        GLsizeiptr size_VBO, \
                        const void* data_VBO, \
                        GLsizeiptr offset_EBO, \
                        GLsizeiptr size_EBO, \
                        const void* data_EBO) { \
    if (!pPlatform_GL || !pBuffer) return; \
    \
    if (size_VBO > 0 && data_VBO) { \
        glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID[0]); \
        glBufferSubData(GL_ARRAY_BUFFER, offset_VBO, size_VBO, data_VBO); \
    } \
    if (size_EBO > 0 && data_EBO) { \
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pBuffer->mID[1]); \
        glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset_EBO, size_EBO, data_EBO); \
    } \
}

#define FcGL_Buffer_VBO_free_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_VBO_free_v, n, )(const FcPlatform_GL_t *pPlatform_GL, \
                            FcGL_Name(FcGL_Buffer_VBO_v, n, _t) *pBuffer) { \
    if (!pPlatform_GL || !pBuffer) return; \
    \
    glBindBuffer(GL_ARRAY_BUFFER, 0); \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); \
    \
    if (pBuffer->mID[0] != 0 || pBuffer->mID[1] != 0) { \
        glDeleteBuffers(2, pBuffer->mID); \
    } \
    memset(pBuffer, 0, sizeof(*pBuffer)); \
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
#undef FcGL_Buffer_VBO_bind_v
#undef FcGL_Buffer_VBO_copy_v
#undef FcGL_Buffer_VBO_free_v

#endif /* FCWINDOW_FCGL_BUFFER_H */
