#ifndef FCTEST_FCUI_SPHERE_H
#define FCTEST_FCUI_SPHERE_H

#include "FcMath.h"
#include "FcUI/FcUI_Setting.h"


FCUIDEF FcVec3f_t FcUI_Algo_sphericalToCartesian(float r, float theta, float phi){
    float x = r * sinf(theta) * cosf(phi);
    float y = r * cosf(theta);
    float z = r * sinf(theta) * sinf(phi);
    return FcVec3f(x, y, z);
};

FCUIDEF void FcUI_Algo_Sphere(FcVec4f_t** mVertices, size_t* length, float radius, size_t stacks, size_t sectors) {
    float mStacks = stacks;
    float mSectors = sectors;
    size_t _i = 0 ;

    *mVertices = (FcVec4f_t*)malloc((stacks + 1) * sectors * 6 * sizeof(FcVec4f_t));
    if (*mVertices) {
        for(float i = 0.0f; i <= mStacks; ++i){
            float theta1 = (i / mStacks) * M_PI;
            float theta2 = (i+1) / stacks * M_PI;
            for (float j = 0.0f; j < sectors; ++j){
                float phi1 = j / sectors * 2 * M_PI;
                float phi2 = (j+1) / sectors * 2 * M_PI;
                FcVec3f_t v1 = FcUI_Algo_sphericalToCartesian(radius, theta1, phi1);
                FcVec3f_t v2 = FcUI_Algo_sphericalToCartesian(radius, theta1, phi2);
                FcVec3f_t v3 = FcUI_Algo_sphericalToCartesian(radius, theta2, phi1);
                FcVec3f_t v4 = FcUI_Algo_sphericalToCartesian(radius, theta2, phi2);

                (*mVertices)[_i++] = FcVec4f(v1.m[0], v1.m[1], v1.m[2], 1);
                (*mVertices)[_i++] = FcVec4f(v2.m[0], v2.m[1], v2.m[2], 1);
                (*mVertices)[_i++] = FcVec4f(v3.m[0], v3.m[1], v3.m[2], 1);

                (*mVertices)[_i++] = FcVec4f(v2.m[0], v2.m[1], v2.m[2], 1);
                (*mVertices)[_i++] = FcVec4f(v4.m[0], v4.m[1], v4.m[2], 1);
                (*mVertices)[_i++] = FcVec4f(v3.m[0], v3.m[1], v3.m[2], 1);
            }
        }
        *length = (size_t)(stacks + 1) * sectors * 6;
    }
}

FCUIDEF void FcUI_Algo_Sphere_free(FcVec4f_t **mVertices) { free(*mVertices); }


#endif // FCTEST_FCUI_SPHERE_H
