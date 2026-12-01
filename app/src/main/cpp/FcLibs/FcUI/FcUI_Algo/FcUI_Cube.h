
#ifndef FCTEST_FCUI_CUBE_H
#define FCTEST_FCUI_CUBE_H

#include "FcUI/FcUI_Setting.h"
#include "FcMath.h"

static const FcVec3f_t FcUI_Cube_vertex[][2] = {
    { {-1.0f, -1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
    { { 1.0f, -1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
    { { 1.0f,  1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
    { { 1.0f,  1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
    { {-1.0f,  1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },
    { {-1.0f, -1.0f, -1.0f}, { 0.0f,  0.0f, -1.0f} },

    { {-1.0f, -1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
    { { 1.0f, -1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
    { {-1.0f,  1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },
    { {-1.0f, -1.0f,  1.0f}, { 0.0f,  0.0f,  1.0f} },

    { {-1.0f,  1.0f,  1.0f}, {-1.0f,  0.0f,  0.0f} },
    { {-1.0f,  1.0f, -1.0f}, {-1.0f,  0.0f,  0.0f} },
    { {-1.0f, -1.0f, -1.0f}, {-1.0f,  0.0f,  0.0f} },
    { {-1.0f, -1.0f, -1.0f}, {-1.0f,  0.0f,  0.0f} },
    { {-1.0f, -1.0f,  1.0f}, {-1.0f,  0.0f,  0.0f} },
    { {-1.0f,  1.0f,  1.0f}, {-1.0f,  0.0f,  0.0f} },

    { { 1.0f,  1.0f,  1.0f}, { 1.0f,  0.0f,  0.0f} },
    { { 1.0f,  1.0f, -1.0f}, { 1.0f,  0.0f,  0.0f} },
    { { 1.0f, -1.0f, -1.0f}, { 1.0f,  0.0f,  0.0f} },
    { { 1.0f, -1.0f, -1.0f}, { 1.0f,  0.0f,  0.0f} },
    { { 1.0f, -1.0f,  1.0f}, { 1.0f,  0.0f,  0.0f} },
    { { 1.0f,  1.0f,  1.0f}, { 1.0f,  0.0f,  0.0f} },

    { {-1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f} },
    { { 1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f} },
    { { 1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f} },
    { { 1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f} },
    { {-1.0f, -1.0f,  1.0f}, { 0.0f, -1.0f,  0.0f} },
    { {-1.0f, -1.0f, -1.0f}, { 0.0f, -1.0f,  0.0f} },

    { {-1.0f,  1.0f, -1.0f}, { 0.0f,  1.0f,  0.0f} },
    { { 1.0f,  1.0f, -1.0f}, { 0.0f,  1.0f,  0.0f} },
    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  1.0f,  0.0f} },
    { { 1.0f,  1.0f,  1.0f}, { 0.0f,  1.0f,  0.0f} },
    { {-1.0f,  1.0f,  1.0f}, { 0.0f,  1.0f,  0.0f} },
    { {-1.0f,  1.0f, -1.0f}, { 0.0f,  1.0f,  0.0f} }
};

FCUIDEF void FcUI_Cube(FcVec4f_t (*pCube)[36], float mScaleX, float mScaleY, float mScaleZ) {
  size_t i;
  for (i = 0; i < 36; i++){
    (*pCube)[i] = FcVec4f_mul(FcVec4f(FcUI_Cube_vertex[i][0].m[0], FcUI_Cube_vertex[i][0].m[1], FcUI_Cube_vertex[i][0].m[2], 1.0f), FcVec4f(mScaleX, mScaleY, mScaleZ, 1));
  }
}

FCUIDEF void FcUI_Cube8_obj(FcVec8f_t(*pCube)[36], FcVec3f_t mPosition, float mScaleX, float mScaleY, float mScaleZ) {
    FcVec3f_t mTMP;
    size_t i;
    for (i = 0; i < 36; i++) {
        mTMP = FcVec3f_add(FcVec3f_mul(FcVec3f(FcUI_Cube_vertex[i][0].m[0], FcUI_Cube_vertex[i][0].m[1], FcUI_Cube_vertex[i][0].m[2]), FcVec3f(mScaleX, mScaleY, mScaleZ)), mPosition);
    
        (*pCube)[i] = FcVec8f(mTMP.m[0], mTMP.m[1], mTMP.m[2], 0, 0, FcUI_Cube_vertex[i][1].m[0], FcUI_Cube_vertex[i][1].m[1], FcUI_Cube_vertex[i][1].m[2]);
    }
}

#endif // FCTEST_FCUI_CUBE_H
