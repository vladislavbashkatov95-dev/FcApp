#ifndef FCWINDOW_FCGL_BUFFER_VAO_H
#define FCWINDOW_FCGL_BUFFER_VAO_H

#include "FcGL_Buffer_Setting.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

#define FcGL_Buffer_VAO_v(n)                                                                                    \
typedef struct FcGL_Name(_FcGL_Buffer_VAO_v, n, _t){                                                            \
     GLuint mID[2];                                                                                             \
     GLuint mVAO;                                                                                               \
}FcGL_Name(FcGL_Buffer_VAO_v, n, _t);                                                                           \
FCDEF void FcGL_Name(FcGL_Buffer_VAO_v, n,)(const FcPlatform_GL_t *pPlatform_GL,                           \
                                                 FcGL_Program_t *pProgram,                                      \
                                                 FcGL_Name(FcGL_Buffer_VAO_v, n, _t) *pBuffer,                  \
                                                 FcGL_Name(FcGL_Buffer_setting_v, n, _t) *pSetting) {       \
    GLint s0, i;                                                                                                \
    glGenBuffers(2, pBuffer->mID);                                                                              \
    glGenVertexArrays(1, &pBuffer->mVAO);                                                                       \
    glBindVertexArray(pBuffer->mVAO);                                                                           \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID[0]);                                                             \
    glBufferData(GL_ARRAY_BUFFER, pSetting->mSizeArray, pSetting->mArrayData, GL_STATIC_DRAW);                  \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pBuffer->mID[1]);                                                     \
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, pSetting->mSizeIndex, pSetting->mIndexData, GL_STATIC_DRAW);          \
    for (i = 0; i < n; i++) {                                                                                   \
        s0 = FcGL_Program_getAttribLocation(pPlatform_GL, pProgram, pSetting->mVertexAttrib[i]);                \
        glEnableVertexAttribArray(s0);                                                                          \
        glVertexAttribPointer(s0, pSetting->mVertexVectorLength[i], GL_FLOAT, GL_FALSE,                           \
                                         pSetting->mVertexStride[i],                                            \
                                         (void *) pSetting->mVertexOffset[i]);                                  \
    }                                                                                                           \
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                                                           \
    glBindVertexArray(0);                                                                                       \
}

#define FcGL_Buffer_bind_v(n)                                       \
FCDEF void FcGL_Name(FcGL_Buffer_VAO_bind_v, n, )(                    \
        const FcPlatform_GL_t* pPlatform_GL,                        \
        FcGL_Name(FcGL_Buffer_VAO_v, n, _t)* pBuffer){              \
    glBindVertexArray(pBuffer->mVAO);                               \
}

#define FcGL_Buffer_copy_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_VAO_copy_v, n, )(\
        const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_VAO_v, n, _t)* pBuffer, \
        GLsizeiptr offset_VBO,\
        GLsizeiptr size_VBO,\
        const void* data_VBO, \
        GLsizeiptr offset_EBO,\
        GLsizeiptr size_EBO,\
        const void* data_EBO) \
{                                                                                       \
    glBindBuffer(GL_ARRAY_BUFFER, pBuffer->mID[0]);                                     \
    glBufferSubData(GL_ARRAY_BUFFER, offset_VBO, size_VBO, data_VBO);                   \
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pBuffer->mID[1]);                             \
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset_EBO, size_EBO, data_EBO);           \
}

#define FcGL_Buffer_free_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_VAO_free_v, n, )(const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_VAO_v, n, _t)* pBuffer){\
    glBindBuffer(GL_ARRAY_BUFFER, 0);\
    glDeleteBuffers(2, pBuffer->mID);\
    memset(pBuffer, 0, sizeof(*pBuffer));\
}


FcGL_Buffer_VAO_v(1);
FcGL_Buffer_VAO_v(2);
FcGL_Buffer_VAO_v(3);
FcGL_Buffer_VAO_v(4);

FcGL_Buffer_bind_v(1);
FcGL_Buffer_bind_v(2);
FcGL_Buffer_bind_v(3);
FcGL_Buffer_bind_v(4);

FcGL_Buffer_copy_v(1);
FcGL_Buffer_copy_v(2);
FcGL_Buffer_copy_v(3);
FcGL_Buffer_copy_v(4);

FcGL_Buffer_free_v(1);
FcGL_Buffer_free_v(2);
FcGL_Buffer_free_v(3);
FcGL_Buffer_free_v(4);

#undef FcGL_Name
#undef FcGL_Buffer_v
#undef FcGL_Buffer_d_v
#undef FcGL_Buffer_set_v
#undef FcGL_Buffer_bind_v
#undef FcGL_Buffer_copy_v
#undef FcGL_Buffer_free_v

#endif //FCWINDOW_FCGL_BUFFER_VAO_H
