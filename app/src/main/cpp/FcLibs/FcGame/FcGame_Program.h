#ifndef _FCGAME_PROGRAM_H_
#define _FCGAME_PROGRAM_H_

#include "FcWindow/FcPlatform/FcPlatform.h"
#include "FcWindow/FcGL/FcGL.h"
#include <time.h>

typedef struct FcGame_Program_t {
    const FcPlatform_GL_t* pPlatform;
	FcUI_Camera_t*		pCamera;
    FcGL_Program_t		mProgram;
	GLint				mMVP_ID;
	GLint				mCamera_ID;
	GLint				mModelView_ID;
	GLint				mResolution;
	GLint				mTime;
}FcGame_Program_t;

FCDEF FcError_t FcGame_Program(const FcPlatform_GL_t* pPlatform, 
	FcGame_Program_t* pProgram, 
	const GLchar* pVertex,
	const GLchar* pTessControl,
	const GLchar* pTessEval,
	const GLchar* pFragment,
	const GLchar* pCompute);

FCDEF void FcGame_Program_bind(FcGame_Program_t* pProgram);
FCDEF GLint FcGame_Program_getUniformLocation(FcGame_Program_t* pProgram, const char* pName);
FCDEF void FcGame_Program_setMVP(FcGame_Program_t* pProgram, FcUI_Camera_t* pCamera);
FCDEF void FcGame_Program_free(FcGame_Program_t* pProgram);

FCDEF FcError_t FcGame_Program(const FcPlatform_GL_t* pPlatform, 
	FcGame_Program_t* pProgram, 
	const GLchar* pVertex,
	const GLchar* pTessControl,
	const GLchar* pTessEval,
	const GLchar* pFragment,
	const GLchar* pCompute) {
    FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pPlatform && pProgram), FCERROR_INVALID_ARGUMENT);
	FCLIBSSAFECALLF(mError, FcGL_Program(pPlatform, pVertex, pTessControl, pTessEval, pFragment, pCompute, &pProgram->mProgram))
	pProgram->pPlatform = pPlatform;
	
	pProgram->mMVP_ID		= FcGL_Program_getUniformLocation(pPlatform, &pProgram->mProgram, "mMVP");
	pProgram->mCamera_ID	= FcGL_Program_getUniformLocation(pPlatform, &pProgram->mProgram, "mCameraPosition");
	pProgram->mModelView_ID = FcGL_Program_getUniformLocation(pPlatform, &pProgram->mProgram, "mModelViewMatrix");
	pProgram->mResolution	= FcGL_Program_getUniformLocation(pPlatform, &pProgram->mProgram, "iResolution");
	pProgram->mTime			= FcGL_Program_getUniformLocation(pPlatform, &pProgram->mProgram, "iTime");
gError:
	return mError;
}

FCDEF GLint FcGame_Program_getUniformLocation(FcGame_Program_t* pProgram, const char* pName) {
	return FcGL_Program_getUniformLocation(pProgram->pPlatform, &pProgram->mProgram, pName);
}

FCDEF void FcGame_Program_bind(FcGame_Program_t* pProgram) {
	FcGL_Program_bind(pProgram->pPlatform, &pProgram->mProgram);
}

FCDEF void FcGame_Program_setMVP(FcGame_Program_t* pProgram, FcUI_Camera_t* pCamera) {
		GLfloat mTmp;
	const FcPlatform_GL_t* pPlatform_GL = pProgram->pPlatform;
	if (pProgram->mMVP_ID != -1) glUniformMatrix4fv(pProgram->mMVP_ID, 1, GL_FALSE, FcUI_Camera_GetMVP(pCamera).ml);
	if (pProgram->mModelView_ID != -1) glUniformMatrix4fv(pProgram->mModelView_ID, 1, GL_FALSE, FcUI_Camera_GetViewMatrix(pCamera).ml);
	if (pProgram->mCamera_ID != -1) glUniform3fv(pProgram->mCamera_ID, 1, FcUI_Camera_GetCameraPosition(pCamera).m);
	if (pProgram->mResolution != -1) glUniform2fv(pProgram->mCamera_ID, 1, FcUI_Camera_GetCameraPosition(pCamera).m);
	if (pProgram->mTime != -1) {
		time_t mTime;
		mTime = time(NULL);
		struct tm* local_time = localtime(&mTime);
		glUniform1fv(pProgram->mCamera_ID, 1, &(mTmp = local_time->tm_hour * 60 + local_time->tm_min));
	}
}


FCDEF void FcGame_Program_free(FcGame_Program_t* pProgram) {
	const FcPlatform_GL_t* pPlatform_GL = pProgram->pPlatform;

	FcGL_Program_free(pPlatform_GL, &pProgram->mProgram);
}

#endif //_FCGAME_PROGRAM_H_
