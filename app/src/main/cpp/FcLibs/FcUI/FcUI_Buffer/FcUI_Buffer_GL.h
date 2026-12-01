#ifndef _FCUI_BUFFER_GL_H_
#define _FCUI_BUFFER_GL_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"

//#include "FcUI_Window.h"
#include "FcUI/FcUI_Program.h"


#define FcUI_Buffer_v4_GL_d(n)				\
typedef struct _FcUI_Buffer_v##n##_GL_t {	\
	const FcPlatform_GL_t*		mPlatform;	\
	FcUI_Memory_t*				mMemory;	\
	FcGL_Buffer_v##n##_t		mBuffer0;	\
}FcUI_Buffer_v##n##_GL_t;						\
typedef struct _FcUI_Buffer_v##n##_GL_config_t{		\
	FcWindow_t* 		mWindow;					\
    FcGL_Program_t* 	mProgram; 					\
	const char* 		mNameAttrib[n];				\
	size_t 				mDataSize;					\
	size_t 				mIndexSize;					\
	float* 				mData;						\
	int* 				mIndex;						\
	size_t				mAttribVectorLength[n];		\
	uint8_t				mReserved[16];				\
}FcUI_Buffer_v##n##_GL_config_t;					\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL(FcUI_Buffer_v##n##_GL_t* pBuffer, FcUI_Buffer_v##n##_GL_config_t* pConfig);							\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_sync(FcUI_Buffer_v##n##_GL_t* pBuffer);																\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_free(FcUI_Buffer_v##n##_GL_t* pBuffer);																\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_config_queue(FcUI_Buffer_v##n##_GL_t* pBuffer, FcUI_Buffer_v##n##_GL_config_t* pConfig);			\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_queue(FcWindow_t* pWindow, void* pBuffer);														\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_bind_queue(FcWindow_t* pWindow, FcUI_Buffer_v##n##_GL_t* pBuffer);								\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_free_queue(FcWindow_t* pWindow, void* pBuffer);													\
FCUIDEF FcGL_Buffer_v##n##_t* FcUI_Buffer_v##n##_GL_getBuffer(FcUI_Buffer_v##n##_GL_t* pBuffer) { return pBuffer ? &pBuffer->mBuffer0 : NULL; };\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL(FcUI_Buffer_v##n##_GL_t* pBuffer, FcUI_Buffer_v##n##_GL_config_t* pConfig) {							\
	size_t mSize;																																\
	FcPlatform_GL_t* mPlatform;																													\
	FcUI_Buffer_v##n##_GL_config_t* mConfig;																									\
	FcError_t mError = FCUI_ERROR_NOERROR;																									\
	FCUISAFECALL(mError, (pBuffer && pConfig), FCUI_ERROR_PARAMETERS);																			\
	pBuffer->mPlatform = FcWindow_getPlatform_GL(pConfig->mWindow);																				\
	mSize = pConfig->mDataSize + pConfig->mIndexSize + sizeof(FcUI_Buffer_v##n##_GL_config_t);													\
	FCUISAFECALLF(mError, FcUI_Memory(&pBuffer->mMemory, mSize, 1));																			\
	mConfig = (FcUI_Buffer_v##n##_GL_config_t*)&pBuffer->mMemory->mData[0];																		\
	mSize = 0;																																	\
	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, 0, (uint8_t*)pConfig, sizeof(FcUI_Buffer_v##n##_GL_config_t)));					\
	mSize += offsetof(FcUI_Buffer_v##n##_GL_config_t, mReserved);																				\
	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, mSize, (uint8_t*)pConfig->mData, pConfig->mDataSize));							\
	mConfig->mData = (float*)mConfig->mReserved;																								\
	mSize += pConfig->mDataSize;																												\
	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, mSize, (uint8_t*)pConfig->mIndex, pConfig->mIndexSize));						\
	mConfig->mIndex = (int*)(mConfig->mReserved + pConfig->mDataSize);																			\
	FCUISAFECALLF(mError, FcUI_Buffer_v##n##_GL_sync(pBuffer));																					\
gError:																																			\
	return mError;																																\
}																																				\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_sync(FcUI_Buffer_v##n##_GL_t* pBuffer) {																\
	size_t mSize;																																\
	FcUI_Buffer_v##n##_GL_config_t* mConfig;																									\
	FcError_t mError = FCUI_ERROR_NOERROR;																									\
	FCUISAFECALL(mError, (pBuffer), FCUI_ERROR_PARAMETERS);																						\
	mConfig = NULL;																																\
	mSize = FcUI_Memory_getSize(pBuffer->mMemory);																								\
	mConfig = (FcUI_Buffer_v##n##_GL_config_t*)FcUI_Memory_getData(pBuffer->mMemory, 0, mSize);													\
	if (mConfig)																																\
		FCUISAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(mConfig->mWindow, FcUI_Buffer_v##n##_GL_queue, (void*)pBuffer));					\
gError:																																			\
	return mError;																																\
}																																				\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_free(FcUI_Buffer_v##n##_GL_t* pBuffer) {																\
	size_t mSize;																																\
	FcUI_Buffer_v##n##_GL_config_t* mConfig;																									\
	FcError_t mError = FCUI_ERROR_NOERROR;																									\
	FCUISAFECALL(mError, (pBuffer), FCUI_ERROR_PARAMETERS);																						\
	mSize = FcUI_Memory_getSize(pBuffer->mMemory);																								\
	mConfig = (FcUI_Buffer_v##n##_GL_config_t*)FcUI_Memory_getData(pBuffer->mMemory, 0, mSize);													\
	if (!mConfig) goto gError;																													\
	FCUISAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(mConfig->mWindow, FcUI_Buffer_v##n##_GL_free_queue, (void*)pBuffer));			\
gError:																																			\
	return mError;																																\
}																																				\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_queue(FcWindow_t* pWindow, void* pBuffer) {														\
	size_t mSize, i, mVertOffset;																												\
	FcUI_Buffer_v##n##_GL_t* mBuffer0;																												\
	FcUI_Buffer_v##n##_GL_config_t* mConfig;																										\
	FcGL_Buffer_setting_v##n##_t mSetting;																											\
	FcError_t mError = FCWINDOW_ERROR_NOERROR;																							\
	FCUISAFECALL(mError, (pBuffer && pWindow), FCWINDOW_ERROR_PARAMETER_0);																		\
	mBuffer0 = (FcUI_Buffer_v##n##_GL_t*)pBuffer;																									\
	mSize = (size_t)FcUI_Memory_getSize(mBuffer0->mMemory);																						\
	FCUISAFECALL(mError, (mConfig = (FcUI_Buffer_v##n##_GL_config_t*)FcUI_Memory_getData(mBuffer0->mMemory, 0, mSize)), FCWINDOW_ERROR_FCUI_MEMORY);\
	mSetting.mArrayData = mConfig->mData;																										\
	mSetting.mIndexData = mConfig->mIndex;																										\
	mSetting.mSizeArray = mConfig->mDataSize;																									\
	mSetting.mSizeIndex = mConfig->mIndexSize;																									\
	for (mSize = i = 0; i < n; i++)																												\
		mSize += mConfig->mAttribVectorLength[i];																								\
	for (mVertOffset = i = 0; i < n; i++) {																										\
		mSetting.mVertexAttrib[i]		= mConfig->mNameAttrib[i];																				\
		mSetting.mVertexVectorLength[i] = mConfig->mAttribVectorLength[i];																		\
		mSetting.mVertexStride[i]		= mSize * sizeof(GLfloat);																				\
		mSetting.mVertexOffset[i]		= mVertOffset * sizeof(GLfloat);																		\
		mVertOffset += mConfig->mAttribVectorLength[i];																							\
	}																																			\
	mBuffer0->mPlatform = FcWindow_getPlatform_GL(mConfig->mWindow);																			\
	FcGL_Buffer_v##n(mBuffer0->mPlatform, mConfig->mProgram, &mBuffer0->mBuffer0, &mSetting);						\
gError:																																			\
	return mError;																																\
}																																				\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_bind_queue(FcWindow_t* pWindow, FcUI_Buffer_v##n##_GL_t* pBuffer) {								\
	FcError_t mError;																													\
	mError = FCWINDOW_ERROR_NOERROR;																											\
	FCUISAFECALL(mError, (pBuffer), FCWINDOW_ERROR_PARAMETER_0);																				\
	FcGL_Buffer_bind_v##n(pBuffer->mPlatform, &pBuffer->mBuffer0);																				\
gError:																																			\
	return mError;																																\
}																																				\
FCUIDEF FcError_t FcUI_Buffer_v##n##_GL_free_queue(FcWindow_t* pWindow, void* pBuffer) {													\
	FcUI_Buffer_v##n##_GL_t* mBuffer0;																											\
	FcError_t mError;																													\
	mError = FCWINDOW_ERROR_NOERROR;																											\
	FCUISAFECALL(mError, (pBuffer), FCWINDOW_ERROR_PARAMETER_0);																				\
	mBuffer0 = (FcUI_Buffer_v##n##_GL_t*)pBuffer;																								\
	FcGL_Buffer_free_v##n(mBuffer0->mPlatform, &mBuffer0->mBuffer0);																			\
	FcUI_Memory_free(&mBuffer0->mMemory);																										\
gError:																																			\
	return mError;																																\
}

FcUI_Buffer_v4_GL_d(1)
FcUI_Buffer_v4_GL_d(2)
FcUI_Buffer_v4_GL_d(3)
FcUI_Buffer_v4_GL_d(4)


//FCUIDEF FcError_t FcUI_Buffer_v2_GL(FcUI_Buffer_v2_GL_t* pBuffer, FcUI_Buffer_v2_GL_config_t* pConfig){
//	size_t mSize;
//	FcPlatform_GL_t* mPlatform;
//	FcUI_Buffer_v2_GL_config_t* mConfig;
//	FcError_t mError = FCUI_ERROR_NOERROR;
//	FCUISAFECALL(mError, (pBuffer && pConfig), FCUI_ERROR_PARAMETERS);
//	pBuffer->mPlatform = FcWindow_getPlatform_GL(pConfig->mWindow);
//	mSize = pConfig->mDataSize + pConfig->mIndexSize + sizeof(FcUI_Buffer_v2_GL_config_t);
//
//	FCUISAFECALLF(mError, FcUI_Memory(&pBuffer->mMemory, mSize, 1));
//
//	mConfig = (FcUI_Buffer_v2_GL_config_t*)&pBuffer->mMemory->mData[0];
//	mSize = 0;
//	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, 0, (uint8_t*)pConfig,  sizeof(FcUI_Buffer_v2_GL_config_t)));
//	mSize += offsetof(FcUI_Buffer_v2_GL_config_t, mReserved);
//	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, mSize, (uint8_t*)pConfig->mData,  pConfig->mDataSize));
//	mConfig->mData = (float*)mConfig->mReserved;
//	mSize += pConfig->mDataSize;
//	FCUISAFECALLF(mError, FcUI_Memory_setData(pBuffer->mMemory, mSize, (uint8_t*)pConfig->mIndex, pConfig->mIndexSize));
//	mConfig->mIndex = (int*)(mConfig->mReserved + pConfig->mDataSize);
//	FCUISAFECALLF(mError, FcUI_Buffer_v2_GL_sync(pBuffer));
//gError:
//	return mError;
//}




//FCUIDEF FcError_t FcUI_Buffer_v2_GL_config_queue(
//	FcUI_Buffer_v2_GL_t* 			pBuffer, 
//	FcUI_Buffer_v2_GL_config_t*	pConfig) {
//
//	FcGL_Buffer_setting_v2_t mSetting;
//	FcError_t mError = FCWINDOW_ERROR_NOERROR;
//	FCUISAFECALL(mError, (pBuffer && pConfig), FCWINDOW_ERROR_PARAMETER_0);
//	mSetting.mArrayData = pConfig->mData;
//	mSetting.mIndexData = pConfig->mIndex;
//	mSetting.mSizeArray = pConfig->mDataSize * sizeof(*pConfig->mData);
//	mSetting.mSizeIndex = pConfig->mIndexSize * sizeof(*pConfig->mIndex);
//	mSetting.mVertexAttrib[0] = pConfig->mNameAttrib[0];
//	mSetting.mVertexAttrib[1] = pConfig->mNameAttrib[1];
//	mSetting.mVertexOffset[0] = 0 * sizeof(GLfloat);
//	mSetting.mVertexOffset[1] = 2 * sizeof(GLfloat);
//	mSetting.mVertexStride[0] = 4 * sizeof(GLfloat);
//	mSetting.mVertexStride[1] = 4 * sizeof(GLfloat);
//	mSetting.mVertexVectorLength[0] = 2;
//	mSetting.mVertexVectorLength[1] = 2;
//
//	pBuffer->mPlatform = FcWindow_getPlatform_GL(pConfig->mWindow);
//	FcGL_Buffer_v2(pBuffer->mPlatform, FcUI_Program_getProgram_GL(pConfig->mProgram), &pBuffer->mBuffer0, &mSetting);
//
//
//gError:
//	return mError;
//}



#endif //_FCUI_BUFFER_GLGPU_H_