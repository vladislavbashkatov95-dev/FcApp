#ifndef _FCTEST_TRIANGLE_H_
#define _FCTEST_TRIANGLE_H_

#include "FcLibs.h"
#include "FcWindow.h"

typedef struct _FcTest_Triangle_t
{
    FcPlatform_t*       mPlatform;
    FcWindow_t          mWindow;
    FcGL_Program_t      mProgram;
    FcGL_Buffer_v1_t    mBuffer;
    GLfloat             mRotationAngles[3];
} FcTest_Triangle_t;

static const GLfloat cube_vertices[] = {
    // передняя грань (y=+1)
    -0.5f, +0.5f, +0.5f,
     0.5f, +0.5f, +0.5f,
     0.5f, -0.5f, +0.5f,
    -0.5f, -0.5f, +0.5f,
    -0.5f, +0.5f, -0.5f,
     0.5f, +0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,
};

static const GLuint cube_indices[] = {
    0, 1, 2,
    0, 2, 3,
    4, 5, 6,
    4, 6, 7,
    4, 0, 3,
    4, 3, 7,
    5, 1, 2,
    5, 2, 6,
    4, 5, 0,
    5, 1, 0,
    3, 2, 6,
    3, 6, 7,
};

static const char* pFcTest_Triangle_Vertex =
GLSL(
    precision mediump float;

    in vec3 aPosition;
    uniform mat4 uMVP;

    void main() {
        gl_Position = uMVP * vec4(aPosition, 1.0);
    }
);

static const char* pFcTest_Triangle_Fragment =
GLSL(
    precision mediump float;

    out vec4 FragColor;

    void main() {
        FragColor = vec4(1.0, 0.5, 0.0, 1.0);
    }
);

FCDEF FcError_t FcWindowGL_Triangle_init(FcWindow_t* pWindow, void* pTriangle);
FCDEF FcError_t FcWindowGL_Triangle_draw(FcWindow_t* pWindow, void* pTriangle);
FCDEF FcError_t FcWindowGL_Triangle_free(FcWindow_t* pWindow, void* pTriangle);

FCDEF FcError_t FcTest_Triangle(FcPlatform_t* pPlatform);

FCDEF FcError_t FcWindowGL_Triangle_init(FcWindow_t* pWindow, void* pTriangle) {
    FcError_t mError = FCERROR_NOERROR;
    FcGL_Buffer_setting_v1_t setting = {0};
    FcTest_Triangle_t* pTri = (FcTest_Triangle_t*)pTriangle;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    if (!pWindow || !pTriangle) {
        mError = FCERROR_INVALID_ARGUMENT;
        goto gError;
    }

    // Инициализация шейдера
    mError = FcGL_Program(pPlatform_GL, pFcTest_Triangle_Vertex, NULL, NULL, pFcTest_Triangle_Fragment, NULL, &pTri->mProgram);
    if (mError) {
        goto gError;
    }

    memset(&setting, 0, sizeof(setting));

    setting.mVertexAttrib[0] = "aPosition";
    setting.mVertexVectorLength[0] = 3;  // <-- 3D точки
    setting.mVertexStride[0] = 0;
    setting.mVertexOffset[0] = 0;

    setting.mArrayData = cube_vertices;
    setting.mSizeArray = sizeof(cube_vertices);

    setting.mIndexData = cube_indices;
    setting.mSizeIndex = sizeof(cube_indices);

    FcGL_Buffer_v1(pPlatform_GL, &pTri->mProgram, &pTri->mBuffer, &setting);

    pTri->mRotationAngles[0] = 0.0f; // X
    pTri->mRotationAngles[1] = 0.0f; // Y
    pTri->mRotationAngles[2] = 0.0f; // Z

gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_Triangle_draw(FcWindow_t* pWindow, void* pTriangle) {
    FcError_t mError = FCERROR_NOERROR;
    FcTest_Triangle_t* pTri = (FcTest_Triangle_t*)pTriangle;
    GLint uMVP;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
    FcMatrix4x4f_t mvp, model;
    FcMatrix4x4f_t projection = FcMatrix4x4f_perspective(45.0f,
                                                         (GLfloat)FcWindow_getWidth(pWindow) / FcWindow_getHeight(pWindow),
                                                         0.1f, 100.0f);
    FcMatrix4x4f_t view = FcMatrix4x4f_lookAt(
            FcVec3f(0.0f, 0.0f, 1.0f),
            FcVec3f(0.0f, 0.0f, 0.0f),
            FcVec3f(0.0f, 1.0f, 0.0f)
    );
    FcMatrix4x4f_t rotX, rotY, rotZ;
    FcVec3f_t axisX = FcVec3f(1.0f, 0.0f, 0.0f);
    FcVec3f_t axisY = FcVec3f(0.0f, 1.0f, 0.0f);
    FcVec3f_t axisZ = FcVec3f(0.0f, 0.0f, 1.0f);
    if (!pWindow || !pTriangle) {
        mError = FCERROR_INVALID_ARGUMENT;
        goto gError;
    }


    model = FcMatrix4x4f_identity();

    {
        rotX = FcMatrix4x4f_rotation(pTri->mRotationAngles[0] * M_PI / 180.0f, axisX);
        model = FcMatrix4x4f_multiply_mm(&model, &rotX);
    }
    {
        rotY = FcMatrix4x4f_rotation(pTri->mRotationAngles[1] * M_PI / 180.0f, axisY);
        model = FcMatrix4x4f_multiply_mm(&model, &rotY);
    }
    {
        rotZ = FcMatrix4x4f_rotation(pTri->mRotationAngles[2] * M_PI / 180.0f, axisZ);
        model = FcMatrix4x4f_multiply_mm(&model, &rotZ);
    }

    mvp = FcMatrix4x4f_multiply_mm(&projection, &view);
    mvp = FcMatrix4x4f_multiply_mm(&mvp, &model);

    glViewport(0, 0, FcWindow_getWidth(pWindow), FcWindow_getHeight(pWindow));
    glClearColor(0.0f, 0.1f, 0.5f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST); 
    glDepthFunc(GL_LESS);

    FcGL_Program_bind(pPlatform_GL, &pTri->mProgram);

    uMVP = FcGL_Program_getUniformLocation(pPlatform_GL, &pTri->mProgram, "uMVP");
    if (uMVP != -1) {
        FcGL_Program_Uniform_bind_m4(pPlatform_GL, &pTri->mProgram, uMVP, &mvp.ml);
    }

    pTri->mRotationAngles[0] += 0.005f;
    pTri->mRotationAngles[1] += 0.008f;

    for (int i = 0; i < 3; i++) {
        if (pTri->mRotationAngles[i] >= 360.0f) {
            pTri->mRotationAngles[i] -= 360.0f;
        }
    }

    FcGL_Buffer_bind_v1(pPlatform_GL, &pTri->mBuffer);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0); 

    glSwapBuffers(pWindow);

gError:
    return mError;
}

FCDEF FcError_t FcWindowGL_Triangle_free(FcWindow_t* pWindow, void* pTriangle) {
    FcError_t mError = FCERROR_NOERROR;
    FcTest_Triangle_t* pTri = (FcTest_Triangle_t*)pTriangle;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    if (!pWindow || !pTriangle) {
        mError = FCERROR_INVALID_ARGUMENT;
        goto gError;
    }

    FcGL_Buffer_free_v1(pPlatform_GL, &pTri->mBuffer);
    FcGL_Program_free(pPlatform_GL, &pTri->mProgram);

gError:
    return mError;
}

FCDEF FcError_t FcTest_Triangle(FcPlatform_t* pPlatform) {
    FcError_t mError = FCERROR_NOERROR;
    FcTest_Triangle_t mTriangle = {0};
    FcWindow_config_t mConfig;

    FCLIBSSAFECALL(mError, pPlatform, FCERROR_INVALID_ARGUMENT);

    mConfig.mHeight = 600;
    mConfig.mWidth = 800;
    mConfig.mX = 0;
    mConfig.mY = 0;

    FCLIBSSAFECALLF(mError, FcWindow(pPlatform, &mTriangle.mWindow, &mConfig));

    FcWindow_GraphicsQueue_t mFunction;

    mFunction.mCallback = FcWindowGL_Triangle_init;
    FCLIBSSAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(&mTriangle.mWindow, mFunction.mCallback, &mTriangle));

    mFunction.mCallback = FcWindowGL_Triangle_draw;
    FCLIBSSAFECALLF(mError, FcWindow_GraphicsQueue_Callback_push_GL(&mTriangle.mWindow, mFunction.mCallback, &mTriangle));

    FCLIBSSAFECALLF(mError, FcWindow_dispatch(&mTriangle.mWindow));

    mFunction.mCallback = FcWindowGL_Triangle_free;
    FCLIBSSAFECALLF(mError, FcWindow_GraphicsQueue_push_GL(&mTriangle.mWindow, mFunction.mCallback, &mTriangle));

    FCLIBSSAFECALLF(mError, FcWindow_free(&mTriangle.mWindow));

gError:
    return mError;
}

#endif //_FCTEST_TRIANGLE_H_
