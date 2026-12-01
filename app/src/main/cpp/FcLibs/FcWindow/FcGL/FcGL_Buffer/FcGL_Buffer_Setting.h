#ifndef _FCGL_BUFFER_SETTING_H_
#define _FCGL_BUFFER_SETTING_H_

#include "FcWindow/FcPlatform/FcPlatform_GL.h"
#include "FcWindow/FcError.h"
#include "FcWindow/FcGL/FcGL_Program/FcGL_Program.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

#define FcGL_Buffer_setting_generator_v(n) \
typedef struct FcGL_Name(FcGL_Buffer_setting_v, n, _t) { \
    const char*     mVertexAttrib[n];        \
    GLint           mVertexVectorLength[n];  \
    GLsizei         mVertexStride[n];        \
    GLintptr        mVertexOffset[n];        \
    const void*     mArrayData;              \
    GLuint          mSizeArray;              \
    const void*     mIndexData;             \
    GLuint          mSizeIndex;             \
} FcGL_Name(FcGL_Buffer_setting_v, n, _t); \
\
typedef struct FcGL_Name(FcGL_Buffer_Array_setting_v, n, _t) { \
    const char*     mVertexAttrib[n]; \
    GLint           mVertexVectorLength[n]; \
    GLsizei         mVertexStride[n]; \
    GLintptr        mVertexOffset[n]; \
    const void*     mArrayData; \
    GLuint          mSizeArray; \
    const void*     mIndexData;           \
    GLuint          mSizeIndex;          \
} FcGL_Name(FcGL_Buffer_Array_setting_v, n, _t);

FcGL_Buffer_setting_generator_v(1);
FcGL_Buffer_setting_generator_v(2);
FcGL_Buffer_setting_generator_v(3);
FcGL_Buffer_setting_generator_v(4);

#undef FcGL_Buffer_setting_generator_v
#undef FcGL_Name

#endif /* _FCGL_BUFFER_SETTING_H_ */
