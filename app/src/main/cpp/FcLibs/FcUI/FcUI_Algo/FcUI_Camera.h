#ifndef FCTEST_FCUI_CAMERA_H
#define FCTEST_FCUI_CAMERA_H

#include "FcMath.h"
#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Window.h"
//#include "glm/glm.hpp"
//#include <glm/ext/matrix_clip_space.hpp>
//#include <glm/ext/matrix_transform.hpp> 

typedef struct FcUI_Camera_t {
    FcUI_Window_t* mWindow;
    FcVec3f_t mPosition;
    FcVec3f_t mFront;
    FcVec3f_t mUp;
    FcVec3f_t mRight;
    FcVec3f_t mWorldUp;

    float mLastX;
    float mLastY;

    float mYaw;
    float mPitch;

    float mMovementSpeed;
    float mMouseSensitivity;
    float mFOV;
    float mAspect;
    float mNear;
    float mFar;

    bool mIsOrthographic;
    float mOrthoLeft, mOrthoRight;
    float mOrthoBottom, mOrthoTop;
}FcUI_Camera_t;

FCUIDEF FcUI_Camera_t FcUI_Camera(FcUI_Window_t* pWindow);
FCUIDEF void FcUI_Camera_setPosition(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, FcVec3f_t position);
FCUIDEF void FcUI_Camera_ProcessMouseMovement(FcUI_Camera_t* pCamera, float x, float y);
FCUIDEF void FcUI_Camera_Keyboard(FcUI_Camera_t* pCamera, char symbol, float speed);
FCUIDEF void FcUI_Camera_Scroll(FcUI_Camera_t* pCamera, float offset);
FCUIDEF void FcUI_Camera_updateCameraVectors(FcUI_Camera_t* pCamera);
FCUIDEF void FcUI_Camera_SetProjectionOrtho(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, float nearPlane, float farPlane, float left, float right, float bottom, float top);
FCUIDEF void FcUI_Camera_setPositionNoVectors(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, FcVec3f_t position);
FCUIDEF void FcUI_Camera_SetProjectionPerspective(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, float fov, float nearPlane, float farPlane);

FCUIDEF FcVec3f_t FcUI_Camera_GetCameraPosition(const FcUI_Camera_t* pCamera) {
    return pCamera->mPosition;
}
FCUIDEF FcMatrix4x4f_t FcUI_Camera_GetViewMatrix(const FcUI_Camera_t *pCamera) {
    return FcMatrix4x4f_lookAt(pCamera->mPosition, FcVec3f_add(pCamera->mPosition, pCamera->mFront), pCamera->mUp);
}
FCUIDEF FcMatrix4x4f_t FcUI_Camera_GetProjectionMatrix(const FcUI_Camera_t *pCamera) {
    if (pCamera->mIsOrthographic) {
        return FcMatrix4x4f_glOrtho(pCamera->mOrthoLeft, pCamera->mOrthoRight,
                                   pCamera->mOrthoBottom, pCamera->mOrthoTop,
                                   pCamera->mNear, pCamera->mFar);
    } else {
        return FcMatrix4x4f_perspective(pCamera->mFOV, pCamera->mAspect, pCamera->mNear, pCamera->mFar);
    }
}
FCUIDEF FcMatrix4x4f_t FcUI_Camera_GetMVP(const FcUI_Camera_t *pCamera) {
    FcMatrix4x4f_t mView, mProj;
    mView = FcUI_Camera_GetViewMatrix(pCamera);
    mProj = FcUI_Camera_GetProjectionMatrix(pCamera);
    return FcMatrix4x4f_multiply_mm(&mView, &mProj); 
}

FCUIDEF void FcUI_Camera_SetProjectionPerspective(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, float fov, float nearPlane, float farPlane) {
    if (!pCamera || !pWindow) return;
    pCamera->mNear = nearPlane;
    pCamera->mFar = farPlane;
    pCamera->mFOV = fov;
    pCamera->mAspect = (float)FcUI_Window_getClientWidth(pWindow) / (float)FcUI_Window_getClientHeight(pWindow);
    pCamera->mIsOrthographic = false;
}

FCUIDEF FcUI_Camera_t FcUI_Camera(FcUI_Window_t* pWindow)
{
    FcUI_Camera_t mCamera;
    mCamera.mLastX              = FcUI_Window_getClientWidth(pWindow) / 2;
    mCamera.mLastY              = FcUI_Window_getClientHeight(pWindow) / 2;
    mCamera.mWindow             = pWindow;
    mCamera.mFar                = 100.0f;
    mCamera.mNear               = 0.1f;
    mCamera.mYaw                = -90.0f;
    mCamera.mPitch              =  0.0f;
    mCamera.mMouseSensitivity   =  1.0f;
    mCamera.mFOV               =  45.0f;
    mCamera.mWorldUp            = FcVec3f(0,1,0);
    mCamera.mPosition           = FcVec3f(0,0,-0.1);
    mCamera.mAspect             = (float)FcUI_Window_getClientWidth(pWindow) / (float)FcUI_Window_getClientHeight(pWindow);
    mCamera.mIsOrthographic     = false;
    FcUI_Camera_updateCameraVectors(&mCamera);
    return mCamera;
}

FCUIDEF void FcUI_Camera_setPosition(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, FcVec3f_t position) {
    pCamera->mLastX = FcUI_Window_getClientWidth(pWindow) / 2;
    pCamera->mLastY = FcUI_Window_getClientHeight(pWindow) / 2;
    pCamera->mWindow = pWindow;
    pCamera->mPosition = position;
    pCamera->mAspect = (float)FcUI_Window_getClientWidth(pWindow) / (float)FcUI_Window_getClientHeight(pWindow);
    FcUI_Camera_updateCameraVectors(pCamera);
}

FCUIDEF void FcUI_Camera_setPositionNoVectors(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, FcVec3f_t position) {
    pCamera->mLastX = FcUI_Window_getClientWidth(pWindow) / 2;
    pCamera->mLastY = FcUI_Window_getClientHeight(pWindow) / 2;
    pCamera->mWindow = pWindow;
    pCamera->mPosition = position;
}

FCUIDEF void FcUI_Camera_SetProjectionOrtho(FcUI_Window_t* pWindow, FcUI_Camera_t* pCamera, float nearPlane, float farPlane, float left, float right, float bottom, float top) {
    if (!pCamera || !pWindow) return;
    pCamera->mNear = nearPlane;
    pCamera->mFar = farPlane;
    pCamera->mOrthoLeft = left;
    pCamera->mOrthoRight = right;
    pCamera->mOrthoBottom = bottom;
    pCamera->mOrthoTop = top;
    pCamera->mIsOrthographic = true;
    FcUI_Camera_updateCameraVectors(pCamera);
}

FCUIDEF void FcUI_Camera_updateCameraVectors(FcUI_Camera_t* pCamera)
{
    float mCosP, mSinP, mSinY, mCosY;
    FcVec3f_t mFront;
    mSinY = sin(pCamera->mYaw * M_PI / 180.f);
    mSinP = sin(pCamera->mPitch * M_PI / 180.f);
    mCosP = cos(pCamera->mPitch * M_PI / 180.f);
    mCosY = cos(pCamera->mYaw * M_PI / 180.f);
    mFront.m[0] = mCosY * mCosP;
    mFront.m[1] = mSinP;
    mFront.m[2] = mSinY * mCosP;
    pCamera->mFront = FcVec3f_norm(mFront);
    pCamera->mRight = FcVec3f_norm(FcVec3f_cross(pCamera->mFront, pCamera->mWorldUp));
    pCamera->mUp    = FcVec3f_norm(FcVec3f_cross(pCamera->mRight, pCamera->mFront));
}
FCUIDEF void FcUI_Camera_ProcessMouseMovement(FcUI_Camera_t* pCamera, float x, float y)
{
    float mX_offset = pCamera->mLastX - x;
    float mY_offset = pCamera->mLastY - y;
    mX_offset *= pCamera->mMouseSensitivity;
    mY_offset *= pCamera->mMouseSensitivity;

    pCamera->mYaw   += mX_offset;
    pCamera->mPitch += mY_offset;

    if (pCamera->mPitch > 89.0f)
        pCamera->mPitch = 89.0f;
    if (pCamera->mPitch < -89.0f)
        pCamera->mPitch = -89.0f;
    FcUI_Camera_updateCameraVectors(pCamera);
    pCamera->mLastX = x;
    pCamera->mLastY = y;
}
FCUIDEF void FcUI_Camera_Keyboard(FcUI_Camera_t* pCamera, char symbol, float speed)
{
    FcVec3f_t mVelocity = FcVec3f(speed, speed, speed);
    if (symbol == 'w')
        pCamera->mPosition = FcVec3f_add(pCamera->mPosition, FcVec3f_mul(pCamera->mFront, mVelocity));
    else if (symbol == 's')
        pCamera->mPosition = FcVec3f_sub(pCamera->mPosition, FcVec3f_mul(pCamera->mFront, mVelocity));
    else if (symbol == 'a')
        pCamera->mPosition = FcVec3f_sub(pCamera->mPosition, FcVec3f_mul(pCamera->mRight, mVelocity)); 
    else if (symbol == 'd')
        pCamera->mPosition = FcVec3f_add(pCamera->mPosition, FcVec3f_mul(pCamera->mRight, mVelocity));
    //printf("%f %f %f\n", pCamera->mPosition.m[0], pCamera->mPosition.m[1], pCamera->mPosition.m[2]);
}

FCUIDEF void FcUI_Camera_Scroll(FcUI_Camera_t* pCamera, float offset)
{
    pCamera->mFOV -= (float)offset;
    if (pCamera->mFOV < 1.0f)
        pCamera->mFOV = 1.0f;
    if (pCamera->mFOV > 45.0f)
        pCamera->mFOV = 45.0f;
}

#endif //FCTEST_FCUI_CAMERA_H