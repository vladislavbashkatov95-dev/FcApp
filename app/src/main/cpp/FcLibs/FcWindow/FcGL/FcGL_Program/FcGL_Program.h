#ifndef __FCGL_PROGRAM_H__
#define __FCGL_PROGRAM_H__

#include "FcWindow/FcPlatform/FcPlatform_GL.h"
#include "FcWindow/FcError.h"

typedef struct FcGL_Program_t {
	GLuint mID;
}FcGL_Program_t;

FCDEF FcError_t FcGL_Program(const FcPlatform_GL_t* pPlatform,
	const GLchar* pVertex,
	const GLchar* pTessControl,
	const GLchar* pTessEval,
	const GLchar* pFragment,
	const GLchar* pCompute,
	FcGL_Program_t* pProgram);
FCDEF GLint FcGL_Program_getUniformLocation(const FcPlatform_GL_t* pPlatform, FcGL_Program_t* pProgram, const GLchar* pName);
FCDEF GLint FcGL_Program_getAttribLocation(const FcPlatform_GL_t* pPlatform, FcGL_Program_t* pProgram, const GLchar* pName);
FCDEF void FcGL_Program_bind(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram);
FCDEF void FcGL_Program_free(const FcPlatform_GL_t* pPlatform, FcGL_Program_t* pProgram);
FCDEF void FcGL_Program_Uniform_bind_f2(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat f0, GLfloat f1);
FCDEF GLuint FcGL_Program_getProgram_ID(FcGL_Program_t* pProgram);

FCDEF GLuint FcGL_Program_getProgram_ID(FcGL_Program_t* pProgram) {
	if (!pProgram)
		return 0;
	else
		return pProgram->mID;
}
FCDEF FcError_t FcGL_Program_checkErrorShader(const FcPlatform_GL_t* pPlatform_GL, GLuint shader, const char* text, GLuint status) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	GLint success_status = GL_TRUE;
	if (!pPlatform_GL || shader == 0) {
		return FCWINDOW_ERROR_PARAMETER_0;
	}

	glGetShaderiv(shader, status, &success_status);
	
	if (success_status == GL_FALSE) {
		GLint infoLength = 0;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLength);
		if (infoLength > 0) {
			GLchar* infoLog = (GLchar*)malloc((size_t)infoLength * sizeof(GLchar));
			if (infoLog) {
				GLint messageLength = 0;
				glGetShaderInfoLog(shader, infoLength, &messageLength, infoLog);
				fprintf(stderr, "[OpenGL Shader Error] %s - %s\n", text, infoLog);
				printf("[OpenGL Shader Error] %s - %s\n", text, infoLog);
				free(infoLog);
			}
		} else {
			fprintf(stderr, "[OpenGL Shader Error] %s - Unknown compilation error (empty log).\n", text);
			printf("[OpenGL Shader Error] %s - Unknown compilation error (empty log).\n", text);
		}
		mError = FCWINDOW_ERROR_GL_COMPILE_STATUS;
	}
	
	return mError;
}


FCDEF FcError_t FcGL_Program_InfoLog(const FcPlatform_GL_t* pPlatform_GL, GLuint program) {
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	GLint infoLength = 0;

	/* Проверяем входные параметры на валидность */
	if (!pPlatform_GL || program == 0) {
		return FCWINDOW_ERROR_PARAMETER_0;
	}

	glGetProgramiv(program, GL_INFO_LOG_LENGTH, &infoLength);
	
	if (infoLength > 0) {
		GLchar* log = (GLchar*)malloc(((size_t)infoLength + 1) * sizeof(GLchar));
		
		if (log) {
			GLint lengthWriteInfo = 0;
			glGetProgramInfoLog(program, infoLength, &lengthWriteInfo, log);
			log[infoLength] = '\0';

			fprintf(stderr, "[OpenGL Program Info] %s\n", log);
			printf("[OpenGL Program Info] %s\n", log);
			
			free(log);
		} else {
			mError = FCWINDOW_ERROR_OOM;
		}
	}
	return mError;
}


FCDEF void FcGL_Program_ValidateLog(const FcPlatform_GL_t* pPlatform_GL, GLuint program) {
	GLint validate_status = GL_TRUE;

	if (!pPlatform_GL || program == 0) {
		return;
	}

	glValidateProgram(program);
	glGetProgramiv(program, GL_VALIDATE_STATUS, &validate_status);
	
	if (validate_status == GL_FALSE) {
		GLint infoLength = 0;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &infoLength);
		
		if (infoLength > 0) {
			GLchar* infoLog = (GLchar*)malloc(((size_t)infoLength + 1) * sizeof(GLchar));
			
			if (infoLog) {
				GLint messageLength = 0;
				glGetProgramInfoLog(program, infoLength, &messageLength, infoLog);
				infoLog[infoLength] = '\0';
				fprintf(stderr, "[OpenGL Program Validation Error]\n%s\n", infoLog);
				printf("[OpenGL Program Validation Error]\n%s\n", infoLog);
				free(infoLog);
			}
		} else {
			fprintf(stderr, "[OpenGL Program Validation Error] Unknown pipeline configuration error (empty log).\n");
			printf("[OpenGL Program Validation Error] Unknown pipeline configuration error (empty log).\n");
		}
	}
}


FCDEF FcError_t FcGL_Program(const FcPlatform_GL_t* pPlatform_GL,
	const GLchar* pVertex,
	const GLchar* pTessControl,
	const GLchar* pTessEval,
	const GLchar* pFragment,
	const GLchar* pCompute,
	FcGL_Program_t* pProgram) 
{
	FcError_t mError = FCWINDOW_ERROR_NOERROR;
	GLuint mVertexShaders = 0, mFragmentShaders = 0, mTessControlShaders = 0, mTessEvalShaders = 0, mComputeShaders = 0;
	GLint mLinkStatus = GL_TRUE;

	if (!pPlatform_GL || !pProgram) {
		return FCWINDOW_ERROR_PARAMETER_0;
	}
	memset(pProgram, 0, sizeof(FcGL_Program_t));

	if (pVertex) {
		mVertexShaders = glCreateShader(GL_VERTEX_SHADER);
		if (mVertexShaders == GL_NONE) {
			mError = FCWINDOW_ERROR_GL_CREATE_VERTEX_SHADER;
			goto gError;
		}
		glShaderSource(mVertexShaders, 1, &pVertex, NULL);
		glCompileShader(mVertexShaders);
		mError = FcGL_Program_checkErrorShader(pPlatform_GL, mVertexShaders, "GL_VERTEX_SHADER", GL_COMPILE_STATUS);
		if (mError) goto gError;
	}

#ifdef GL_TESS_CONTROL_SHADER
	if (pTessControl) {
		mTessControlShaders = glCreateShader(GL_TESS_CONTROL_SHADER);
		if (mTessControlShaders == GL_NONE) {
			mError = FCWINDOW_ERROR_GL_CREATE_TESS_CONTROL_SHADER;
			goto gError;
		}
		glShaderSource(mTessControlShaders, 1, &pTessControl, NULL);
		glCompileShader(mTessControlShaders);
		mError = FcGL_Program_checkErrorShader(pPlatform_GL, mTessControlShaders, "GL_TESS_CONTROL_SHADER", GL_COMPILE_STATUS);
		if (mError) goto gError;
	}
#endif

#ifdef GL_TESS_EVALUATION_SHADER
	if (pTessEval) {
		mTessEvalShaders = glCreateShader(GL_TESS_EVALUATION_SHADER);
		if (mTessEvalShaders == GL_NONE) {
			mError = FCWINDOW_ERROR_GL_CREATE_TESS_EVALUATION_SHADER;
			goto gError;
		}
		glShaderSource(mTessEvalShaders, 1, &pTessEval, NULL);
		glCompileShader(mTessEvalShaders);
		mError = FcGL_Program_checkErrorShader(pPlatform_GL, mTessEvalShaders, "GL_TESS_EVALUATION_SHADER", GL_COMPILE_STATUS);
		if (mError) goto gError;
	}
#endif
	if (pFragment) {
		mFragmentShaders = glCreateShader(GL_FRAGMENT_SHADER);
		if (mFragmentShaders == GL_NONE) {
			mError = FCWINDOW_ERROR_GL_CREATE_FRAGMENT_SHADER;
			goto gError;
		}
		glShaderSource(mFragmentShaders, 1, &pFragment, NULL);
		glCompileShader(mFragmentShaders);
		mError = FcGL_Program_checkErrorShader(pPlatform_GL, mFragmentShaders, "GL_FRAGMENT_SHADER", GL_COMPILE_STATUS);
		if (mError) goto gError;
	}

#ifdef GL_COMPUTE_SHADER
	if (pCompute) {
		mComputeShaders = glCreateShader(GL_COMPUTE_SHADER);
		if (mComputeShaders == GL_NONE) {
			mError = FCWINDOW_ERROR_GL_CREATE_COMPUTE_SHADER;
			goto gError;
		}
		glShaderSource(mComputeShaders, 1, &pCompute, NULL);
		glCompileShader(mComputeShaders);
		mError = FcGL_Program_checkErrorShader(pPlatform_GL, mComputeShaders, "GL_COMPUTE_SHADER", GL_COMPILE_STATUS);
		if (mError) goto gError;
	}
#endif

	pProgram->mID = glCreateProgram();
	if (pProgram->mID == 0) {
		mError = FCWINDOW_ERROR_WINAPI;
		goto gError;
	}

	if (mVertexShaders)       glAttachShader(pProgram->mID, mVertexShaders);
	if (mTessControlShaders)  glAttachShader(pProgram->mID, mTessControlShaders);
	if (mTessEvalShaders)     glAttachShader(pProgram->mID, mTessEvalShaders);
	if (mFragmentShaders)     glAttachShader(pProgram->mID, mFragmentShaders);
	if (mComputeShaders)      glAttachShader(pProgram->mID, mComputeShaders);

	glLinkProgram(pProgram->mID);

	glGetProgramiv(pProgram->mID, GL_LINK_STATUS, &mLinkStatus);
	if (mLinkStatus == GL_FALSE) {
		FcGL_Program_InfoLog(pPlatform_GL, pProgram->mID);
		mError = FCWINDOW_ERROR_GL_COMPILE_STATUS;
		goto gError;
	}

	FcGL_Program_ValidateLog(pPlatform_GL, pProgram->mID);

gError:
	if (pProgram->mID != 0) {
		if (mVertexShaders)      glDetachShader(pProgram->mID, mVertexShaders);
		if (mFragmentShaders)    glDetachShader(pProgram->mID, mFragmentShaders);
		if (mComputeShaders)     glDetachShader(pProgram->mID, mComputeShaders);
		if (mTessEvalShaders)    glDetachShader(pProgram->mID, mTessEvalShaders);
		if (mTessControlShaders) glDetachShader(pProgram->mID, mTessControlShaders);
		
		if (mError != FCWINDOW_ERROR_NOERROR) {
			glDeleteProgram(pProgram->mID);
			pProgram->mID = 0;
		}
	}
	if (mVertexShaders)      glDeleteShader(mVertexShaders);
	if (mFragmentShaders)    glDeleteShader(mFragmentShaders);
	if (mComputeShaders)     glDeleteShader(mComputeShaders);
	if (mTessEvalShaders)    glDeleteShader(mTessEvalShaders);
	if (mTessControlShaders) glDeleteShader(mTessControlShaders);

	return mError;
}


FCDEF void FcGL_Program_bind(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram) {
	glUseProgram(pProgram->mID);
}

FCDEF void FcGL_Program_free(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram) {
	if (pProgram->mID) glDeleteProgram(pProgram->mID);
	memset(pProgram, 0, sizeof(FcGL_Program_t));
}

FCDEF GLint FcGL_Program_getUniformLocation(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, const GLchar* pName) {
	return glGetUniformLocation(pProgram->mID, pName);
}

FCDEF GLint FcGL_Program_getAttribLocation(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, const GLchar* pName) {
	return glGetAttribLocation(pProgram->mID, pName);
}

FCDEF void FcGL_Program_Uniform_bind_i1(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLint i0) {
	glUniform1i(mID, i0);
}
FCDEF void FcGL_Program_Uniform_bind_f1(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat f0) {
	glUniform1f(mID, f0);
}
FCDEF void FcGL_Program_Uniform_bind_f2(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat f0, GLfloat f1) {
	glUniform2f(mID, f0, f1);
}
FCDEF void FcGL_Program_Uniform_bind_fv2(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLsizei count, GLfloat* pValue) {
	glUniform2fv(mID, count, pValue);
}
FCDEF void FcGL_Program_Uniform_bind_iv1(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLsizei count, GLint* pValue) {
	glUniform1iv(mID, count, pValue);
}
FCDEF void FcGL_Program_Uniform_bind_f3(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat f0, GLfloat f1, GLfloat f2) {
	glUniform3f(mID, f0, f1, f2);
}
FCDEF void FcGL_Program_Uniform_bind_f4(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat f0, GLfloat f1, GLfloat f2, GLfloat f3) {
	glUniform4f(mID, f0, f1, f2, f3);
}
FCDEF void FcGL_Program_Uniform_bind_m3(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat(*pMatrix)[9]) {
	glUniformMatrix3fv(mID, 1, GL_FALSE, *pMatrix);
}
FCDEF void FcGL_Program_Uniform_bind_m4(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, GLint mID, GLfloat(*pMatrix)[16]) {
	glUniformMatrix4fv(mID, 1, GL_FALSE, *pMatrix);
}

#endif //__FCGL_PROGRAM_H__
