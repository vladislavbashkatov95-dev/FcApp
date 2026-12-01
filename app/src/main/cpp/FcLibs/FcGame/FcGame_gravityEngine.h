#ifndef _FCGAME_ENGINE_H_
#define _FCGAME_ENGINE_H_

#include "../FcLibs/FcLibs_config.h"

#define G (6.673e-11)

typedef struct _FcGame_GravityEngine_t {


}FcGame_GravityEngine_t;


typedef struct _FcGame_GravityBody2d_t {
    FcVec2f_t mPosition;
    FcVec2f_t mDirection;
    FcVec2f_t mVelocity;
    float   mMass;
}FcGame_GravityBody2d_t;

FCDEF FcGame_GravityBody2d_t FcGame_GravityBody2d(FcVec2f_t mPosition, FcVec2f_t mDirection, FcVec2f_t mVelocity, float mMass) {
    FcGame_GravityBody2d_t mBody;
    mBody.mPosition = mPosition;
    mBody.mDirection = mDirection;
    mBody.mVelocity = mVelocity;
    mBody.mMass = mMass;
    return mBody;
}

FCDEF FcGame_GravityBody2d_t FcGame_GravityBody2d_gravity(FcGame_GravityBody2d_t a, FcGame_GravityBody2d_t b, float dt) {
    FcVec2f_t mDirection = FcVec2f_sub(b.mPosition, a.mPosition);

    float distance = sqrt(mDirection.m[0] * mDirection.m[0] + mDirection.m[1] * mDirection.m[1]);
    if (distance == 0) return a; 
    float force = (G * a.mMass * b.mMass) / (distance * distance);
    FcVec2f_t normalizedDirection = FcVec2f_div(mDirection, FcVec2f(distance, distance));
    FcVec2f_t accelerationA = FcVec2f_mul(FcVec2f(force / a.mMass, force / a.mMass), normalizedDirection);

    a.mVelocity = FcVec2f_add(a.mVelocity, FcVec2f_mul(accelerationA, FcVec2f(dt, dt)));
    return a;
}

FCDEF void FcGame_GravityBody2d_update(FcGame_GravityBody2d_t* pBody, float dt) {
    pBody->mPosition = FcVec2f_add(pBody->mPosition, FcVec2f_mul(pBody->mVelocity, FcVec2f(dt, dt)));

}


#endif //_FCGAME_ENGINE_H_