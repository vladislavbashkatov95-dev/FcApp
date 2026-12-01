#ifndef _ZUMA_PROGRAM_H_
#define _ZUMA_PROGRAM_H_

#include "FcLibs.h"

static const char* FcGame_Zuma_vertex = GLSL(
uniform mat4 MVP;

in vec3 aPosition;

void main(void)
{
    gl_Position = MVP * vec4(aPosition, 1.0);
}
);
static const char* FcGame_Zuma_tesc = GLSL(

layout(vertices = 16) out;

uniform float TessLevel;

void main()
{
    gl_out[gl_InvocationID].gl_Position = gl_in[gl_InvocationID].gl_Position;

    gl_TessLevelOuter[0] = TessLevel;
    gl_TessLevelOuter[1] = TessLevel;
    gl_TessLevelOuter[2] = TessLevel;
    gl_TessLevelOuter[3] = TessLevel;
    gl_TessLevelInner[0] = TessLevel;
    gl_TessLevelInner[1] = TessLevel;

}
);
static const char* FcGame_Zuma_tese = GLSL(

    layout(quads, equal_spacing) in;

void main()
{
    float   x = gl_TessCoord.x;            
    float   y = gl_TessCoord.y;
    vec4    u = vec4(1.0, x, x * x, x * x * x);
    vec4    v = vec4(1.0, y, y * y, y * y * y);
    mat4    b = mat4(1, 0, 0, 0,
        -3, 3, 0, 0,
        3, -6, 3, 0,
        -1, 3, -3, 1);

    vec4    bu = b * u;                
    vec4    bv = b * v;                 

    vec4 p00 = gl_in[0].gl_Position;
    vec4 p10 = gl_in[1].gl_Position;
    vec4 p20 = gl_in[2].gl_Position;
    vec4 p30 = gl_in[3].gl_Position;
    vec4 p01 = gl_in[4].gl_Position;
    vec4 p11 = gl_in[5].gl_Position;
    vec4 p21 = gl_in[6].gl_Position;
    vec4 p31 = gl_in[7].gl_Position;
    vec4 p02 = gl_in[8].gl_Position;
    vec4 p12 = gl_in[9].gl_Position;
    vec4 p22 = gl_in[10].gl_Position;
    vec4 p32 = gl_in[11].gl_Position;
    vec4 p03 = gl_in[12].gl_Position;
    vec4 p13 = gl_in[13].gl_Position;
    vec4 p23 = gl_in[14].gl_Position;
    vec4 p33 = gl_in[15].gl_Position;

    gl_Position = bu.x * (bv.x * p00 + bv.y * p01 + bv.z * p02 + bv.w * p03) +
        bu.y * (bv.x * p10 + bv.y * p11 + bv.z * p12 + bv.w * p13) +
        bu.z * (bv.x * p20 + bv.y * p21 + bv.z * p22 + bv.w * p23) +
        bu.w * (bv.x * p30 + bv.y * p31 + bv.z * p32 + bv.w * p33);
}
);

static const char* FcGame_Zuma_fragment = GLSL(
    out vec4 color;

void main(void)
{
    color = vec4(1.0);
}
);

typedef struct _Zuma_Program_t {
    const FcPlatform_GL_t* mPlatform_GL;
	FcGL_Program_t      mProgram;
    GLint               mTessilationFactor;
    GLint               mLightPosition;
    GLint               mViewPosition;
    GLint               mView;
    GLint               mMVP;
}Zuma_Program_t;


FCDEF FcError_t Zuma_Program(const FcPlatform_GL_t* pPlatform_GL, Zuma_Program_t* pZuma);
FCDEF FcError_t Zuma_Program_use(Zuma_Program_t* pZuma);
FCDEF void      Zuma_Program_setTesselationFactor(Zuma_Program_t* pZuma, GLfloat mValue);
FCDEF void      Zuma_Program_setLightPosition(Zuma_Program_t* pZuma, FcVec3f_t value);
FCDEF void      Zuma_Program_setCameraPosition(Zuma_Program_t* pZuma, FcVec3f_t value);
FCDEF void      Zuma_Program_setViewMatrix(Zuma_Program_t* pZuma, FcMatrix4x4f_t value);
FCDEF void      Zuma_Program_setMVP_Matrix(Zuma_Program_t* pZuma, FcMatrix4x4f_t value);
FCDEF FcError_t Zuma_Program_free(Zuma_Program_t* pZuma);


FCDEF FcError_t Zuma_Program(const FcPlatform_GL_t* pPlatform_GL, Zuma_Program_t* pZuma) {
	FcError_t mError = FCERROR_NOERROR;
    FCLIBSSAFECALL(mError, pZuma, FCERROR_INVALID_ARGUMENT);
    FCLIBSSAFECALLF(mError, FcGL_Program(pPlatform_GL, FcGame_Zuma_vertex, NULL, NULL/*FcGame_Zuma_tesc, FcGame_Zuma_tese*/, FcGame_Zuma_fragment, NULL, &pZuma->mProgram));

    //FcGame_Program_bind(&pZuma->mProgram);
    pZuma->mPlatform_GL         = pPlatform_GL;
    pZuma->mTessilationFactor   = glGetUniformLocation(pZuma->mProgram.mID, "TessLevel");
    pZuma->mLightPosition       = glGetUniformLocation(pZuma->mProgram.mID, "lightPos");
    pZuma->mViewPosition        = glGetUniformLocation(pZuma->mProgram.mID, "viewPos");
    pZuma->mView                = glGetUniformLocation(pZuma->mProgram.mID, "view");
    pZuma->mMVP                 = glGetUniformLocation(pZuma->mProgram.mID, "MVP");

    //glPatchParameteri(GL_PATCH_VERTICES, 16);

gError:
    return mError;
}
FCDEF void      Zuma_Program_setMVP_Matrix(Zuma_Program_t* pZuma, FcMatrix4x4f_t value) {
    const FcPlatform_GL_t* pPlatform_GL = pZuma->mPlatform_GL;
    glUniformMatrix4fv(pZuma->mMVP, 1, GL_FALSE, value.ml);
}
FCDEF void      Zuma_Program_setViewMatrix(Zuma_Program_t* pZuma, FcMatrix4x4f_t value) {
    const FcPlatform_GL_t* pPlatform_GL = pZuma->mPlatform_GL;
    glUniformMatrix4fv(pZuma->mView, 1, GL_FALSE, value.ml);
}
FCDEF void Zuma_Program_setCameraPosition(Zuma_Program_t* pZuma, FcVec3f_t value) {
    const FcPlatform_GL_t* pPlatform_GL = pZuma->mPlatform_GL;
    glUniform3f(pZuma->mViewPosition, value.m[0], value.m[1], value.m[2]);
}
FCDEF void Zuma_Program_setTesselationFactor(Zuma_Program_t* pZuma, GLfloat value) {
    const FcPlatform_GL_t* pPlatform_GL = pZuma->mPlatform_GL;
    glUniform1f(pZuma->mTessilationFactor, value);
}

FCDEF void Zuma_Program_setLightPosition(Zuma_Program_t* pZuma, FcVec3f_t value) {
    const FcPlatform_GL_t* pPlatform_GL = pZuma->mPlatform_GL;
    glUniform3f(pZuma->mLightPosition, value.m[0], value.m[1], value.m[2]);
}
FCDEF FcError_t Zuma_Program_use(Zuma_Program_t* pZuma) {
    FcError_t mError = FCERROR_NOERROR;
    FCLIBSSAFECALL(mError, pZuma, FCERROR_INVALID_ARGUMENT);

    FcGL_Program_bind(pZuma->mPlatform_GL, &pZuma->mProgram);
gError:
    return mError;
}

FCDEF FcError_t Zuma_Program_free(Zuma_Program_t* pZuma) {
    FcError_t mError = FCERROR_NOERROR;
    FCLIBSSAFECALL(mError, pZuma, FCERROR_INVALID_ARGUMENT);
    FcGL_Program_free(pZuma->mPlatform_GL, &pZuma->mProgram);
gError:
    return mError;
}

#endif //_ZUMA_PROGRAM_H_