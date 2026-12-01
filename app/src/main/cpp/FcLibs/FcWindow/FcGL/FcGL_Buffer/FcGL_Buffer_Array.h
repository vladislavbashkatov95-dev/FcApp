#ifndef _FCGL_BUFFER_ARRAY_H_
#define _FCGL_BUFFER_ARRAY_H_

#include "FcGL_Buffer_Array_VBO.h"
#include "FcGL_Buffer_Array_VAO.h"

//#include "../FcGL/FcGL_Buffer/FcGL_Buffer_Array_VBO.h"
//#include "../FcGL/FcGL_Buffer/FcGL_Buffer_Array_VAO.h"

#define FcGL_Name(name0, name1, name2) name0##name1##name2

typedef enum FcGL_Buffer_Array_type_e {
	FCGL_BUFFER_ARRAY_TYPE_ERROR,
	FCGL_BUFFER_ARRAY_TYPE_VAO_V1,
	FCGL_BUFFER_ARRAY_TYPE_VAO_V2,
	FCGL_BUFFER_ARRAY_TYPE_VAO_V3,
	FCGL_BUFFER_ARRAY_TYPE_VAO_V4,
	FCGL_BUFFER_ARRAY_TYPE_VBO_V1,
	FCGL_BUFFER_ARRAY_TYPE_VBO_V2,
	FCGL_BUFFER_ARRAY_TYPE_VBO_V3,
	FCGL_BUFFER_ARRAY_TYPE_VBO_V4
}FcGL_Buffer_Array_type_e;

#define FcGL_Buffer_Array_v(n)                            \
typedef struct FcGL_Name(_FcGL_Buffer_Array_v, n, _t){    \
		FcGL_Buffer_Array_type_e mType;					\
	union {											\
		FcGL_Buffer_Array_VAO_v##n##_t mVAO_##n;			\
		FcGL_Buffer_Array_VBO_v##n##_t mVBO_##n;			\
	}mSetting;										\
}FcGL_Name(FcGL_Buffer_Array_v, n, _t);					\
FCDEF void FcGL_Buffer_Array_v##n(const FcPlatform_GL_t* pPlatform_GL,		\
											FcGL_Program_t* pProgram,					\
											FcGL_Buffer_Array_v##n##_t* pBuffer,				\
											FcGL_Buffer_Array_setting_v##n##_t* pSetting) {	\
	if (FcGL_Buffer_VersionVAO(pPlatform_GL)) {												\
		pBuffer->mType = FCGL_BUFFER_ARRAY_TYPE_VAO_V##n;											\
		FcGL_Buffer_Array_VAO_v##n(pPlatform_GL, pProgram, &pBuffer->mSetting.mVAO_##n, pSetting);	\
	}																						\
	else {																					\
		pBuffer->mType = FCGL_BUFFER_ARRAY_TYPE_VBO_V##n;											\
		FcGL_Buffer_Array_VBO_v##n(pPlatform_GL, pProgram, &pBuffer->mSetting.mVBO_##n, pSetting);	\
	}																						\
};

#define FcGL_Buffer_Array_bind_v(n)                               \
FCDEF void FcGL_Name(FcGL_Buffer_Array_bind_v, n, )(              \
        const FcPlatform_GL_t* pPlatform_GL,                \
        FcGL_Name(FcGL_Buffer_Array_v, n, _t)* pBuffer){			\
	if (pBuffer->mType == FCGL_BUFFER_ARRAY_TYPE_VAO_V##n)		\
		FcGL_Buffer_Array_VAO_bind_v##n(pPlatform_GL, &pBuffer->mSetting.mVAO_##n);	\
	else													\
		FcGL_Buffer_Array_VBO_bind_v##n(pPlatform_GL, &pBuffer->mSetting.mVBO_##n);	\
}

#define FcGL_Buffer_Array_copy_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_copy_v, n, )(\
        const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_Array_v, n, _t)* pBuffer, \
        GLsizeiptr offset_VBO,\
        GLsizeiptr size_VBO,\
        const void* data_VBO) \
{                                                                                       \
	if (pBuffer->mType == FCGL_BUFFER_ARRAY_TYPE_VAO_V##n)		\
		FcGL_Buffer_Array_VAO_copy_v##n(pPlatform_GL, &pBuffer->mSetting.mVAO_##n, offset_VBO, size_VBO, data_VBO);	\
	else													\
		FcGL_Buffer_Array_VBO_copy_v##n(pPlatform_GL, &pBuffer->mSetting.mVBO_##n, offset_VBO, size_VBO, data_VBO);	\
}

#define FcGL_Buffer_Array_free_v(n) \
FCDEF void FcGL_Name(FcGL_Buffer_Array_free_v, n, )(const FcPlatform_GL_t* pPlatform_GL,\
        FcGL_Name(FcGL_Buffer_Array_v, n, _t)* pBuffer){\
	if (pBuffer->mType == FCGL_BUFFER_ARRAY_TYPE_VAO_V##n)		\
		FcGL_Buffer_Array_VAO_free_v##n(pPlatform_GL, &pBuffer->mSetting.mVAO_##n);	\
	else													\
		FcGL_Buffer_Array_VBO_free_v##n(pPlatform_GL, &pBuffer->mSetting.mVBO_##n);	\
}

//FCDEF GLboolean FcGL_Buffer_VersionVAO(const FcPlatform_GL_t* pPlatform_GL) {
//	const GLubyte* pVersion;
//	GLuint i, mMajorMinor[2] = {0, 0};
//	pVersion = glGetString(GL_VERSION);
//	for (i = 0; i < 2; i++, pVersion++)
//		while (*pVersion != '.' && pVersion != NULL) {
//			mMajorMinor[i] |= *pVersion - '0';
//			mMajorMinor[i] *= 10;
//			pVersion++;
//		}
//	if (mMajorMinor[0] * 10 + mMajorMinor[1] > 31)
//		return GL_TRUE;
//	return GL_FALSE;
//}
  

FcGL_Buffer_Array_v(1)
FcGL_Buffer_Array_v(2)
FcGL_Buffer_Array_v(3)
FcGL_Buffer_Array_v(4)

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

#undef FcGL_Buffer_Array_free_v
#undef FcGL_Buffer_Array_copy_v
#undef FcGL_Buffer_Array_bind_v
#undef FcGL_Buffer_Array_v
#undef FcGL_Name



#endif //_FCGL_BUFFER_ARRAY_H_