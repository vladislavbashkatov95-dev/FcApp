#ifndef _FCUI_POLIGON_H_
#define _FCUI_POLIGON_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcMath.h"

typedef struct _FcUI_Poligon_t {
	size_t mCount;
	FcVec2f_t mPoints[4];
}FcUI_Poligon_t;

typedef struct _FcUI_Rect_t {
    FcVec2f_t mTopLeft;
    FcVec2f_t mBottomLeft;
    FcVec2f_t mBottomRight;
    FcVec2f_t mTopRight;
}FcUI_Rect_t;

FCUIDEF FcVec2f_t FcUI_CollisionLineLine(FcVec2f_t P0, FcVec2f_t P1, FcVec2f_t Q0, FcVec2f_t Q1) {
    float d, t, u;
    d = (P1.m[0] - P0.m[0]) * (Q1.m[1] - Q0.m[1]) + (P1.m[1] - P0.m[1]) * (Q0.m[0] - Q1.m[0]);
    if (d == 0) return FcVec2f(0,0);
    t = ((Q0.m[0] - P0.m[0]) * (Q1.m[1] - Q0.m[1]) + (Q0.m[1] - P0.m[1]) * (Q0.m[0] - Q1.m[0])) / d;
    u = ((Q0.m[0] - P0.m[0]) * (P1.m[1] - P0.m[1]) + (Q0.m[1] - P0.m[1]) * (P0.m[0] - P1.m[0])) / d;
    if (0 <= t && t <= 1 && 0 <= u && u <= 1)
        return FcVec2f(P1.m[0] * t + P0.m[0] * (1 - t), P1.m[1] * t + P0.m[1] * (1 - t));
    return FcVec2f(0, 0);
}

FCUIDEF bool FcUI_CollisionLineLine_b(FcVec2f_t P0, FcVec2f_t P1, FcVec2f_t Q0, FcVec2f_t Q1) {
    float d, t, u;
    d = (P1.m[0] - P0.m[0]) * (Q1.m[1] - Q0.m[1]) + (P1.m[1] - P0.m[1]) * (Q0.m[0] - Q1.m[0]);
    if (d == 0) return false;
    t = ((Q0.m[0] - P0.m[0]) * (Q1.m[1] - Q0.m[1]) + (Q0.m[1] - P0.m[1]) * (Q0.m[0] - Q1.m[0])) / d;
    u = ((Q0.m[0] - P0.m[0]) * (P1.m[1] - P0.m[1]) + (Q0.m[1] - P0.m[1]) * (P0.m[0] - P1.m[0])) / d;
    return (0 <= t && t <= 1 && 0 <= u && u <= 1);

}

FCUIDEF bool colideRectLine(FcUI_Rect_t* rect, FcVec2f_t p1, FcVec2f_t p2) {
    return (FcUI_CollisionLineLine_b(p1, p2, rect->mTopLeft, rect->mBottomLeft) ||
            FcUI_CollisionLineLine_b(p1, p2, rect->mBottomLeft, rect->mBottomRight) ||
            FcUI_CollisionLineLine_b(p1, p2, rect->mBottomRight, rect->mTopRight) ||
            FcUI_CollisionLineLine_b(p1, p2, rect->mTopRight, rect->mTopLeft));
}

FCUIDEF bool collideRectPolygon(FcUI_Rect_t* rect, FcUI_Poligon_t* polygon) {
    size_t i;
    bool mResult = false;
    for (i = 0; i + 1 < polygon->mCount; i++) {
        if (colideRectLine(rect, polygon->mPoints[i], polygon->mPoints[i + 1]))
            mResult = true;
    }
    return mResult;
}



#endif //_FCUI_POLIGON_H_