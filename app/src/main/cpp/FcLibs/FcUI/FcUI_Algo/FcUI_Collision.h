#ifndef _FCUI_COLLISION_H_
#define _FCUI_COLLISION_H_

#include "FcMath.h"
#include "FcUI_Poligon.h"

typedef struct FcUI_Collision_t {
    bool WillIntersect;
    bool Intersect;
    FcVec2f_t MinimumTranslationVector;
}FcUI_Collision_t;


void ProjectPolygon(FcVec2f_t axis, FcUI_Poligon_t* polygon,
    float* min, float* max) {
    float mDotProduct = FcVec2f_dot(axis, polygon->mPoints[0]);
    *min = mDotProduct;
    *max = mDotProduct;
    for (int i = 0; i < polygon->mCount; i++) {
        mDotProduct = FcVec2f_dot(polygon->mPoints[i], axis);
        if (mDotProduct < *min) {
            *min = mDotProduct;
        }
        else {
            if (mDotProduct > *max) {
                *max = mDotProduct;
            }
        }
    }
}

float IntervalDistance(float minA, float maxA, float minB, float maxB) {
    if (minA < minB) {
        return minB - maxA;
    }
    else {
        return minA - maxB;
    }
}

FcUI_Collision_t PolygonCollision(FcUI_Poligon_t* polygonA,
    FcUI_Poligon_t* polygonB, FcVec2f_t velocity) {

    FcUI_Collision_t result = { 0 };
    result.Intersect = true;
    result.WillIntersect = true;

    int edgeCountA = polygonA->mCount;
    int edgeCountB = polygonB->mCount;
    float minIntervalDistance = FLT_MAX;
    FcVec2f_t translationAxis = { 0 };
    FcVec2f_t edge;

    for (int edgeIndex = 0; edgeIndex < edgeCountA + edgeCountB; edgeIndex++) {
        if (edgeIndex < edgeCountA) {
            edge = polygonA->mPoints[edgeIndex];
        }
        else {
            edge = polygonB->mPoints[edgeIndex - edgeCountA];
        }

        FcVec2f_t axis = { edge.m[0], -edge.m[1] };
        axis = FcVec2f_norm(axis);
     
        float minA = 0; float minB = 0; float maxA = 0; float maxB = 0;
        ProjectPolygon(axis, polygonA, &minA, &maxA);
        ProjectPolygon(axis, polygonB, &minB, &maxB);

        if (IntervalDistance(minA, maxA, minB, maxB) > 0)\
            result.Intersect = false;
        float velocityProjection = FcVec2f_dot(axis, velocity);

        if (velocityProjection < 0) {
            minA += velocityProjection;
        }
        else {
            maxA += velocityProjection;
        }

        float intervalDistance = IntervalDistance(minA, maxA, minB, maxB);
        if (intervalDistance > 0) result.WillIntersect = false;

        if (!result.Intersect && !result.WillIntersect) break;

        intervalDistance = fabs(intervalDistance);
        if (intervalDistance < minIntervalDistance) {
            minIntervalDistance = intervalDistance;
            translationAxis = axis;

            Vector d = polygonA.Center - polygonB.Center;
            if (d.DotProduct(translationAxis) < 0)
                translationAxis = -translationAxis;
        }
    }

    if (result.WillIntersect)
        result.MinimumTranslationVector =
        translationAxis * minIntervalDistance;

    return result;
}



#endif //_FCUI_COLLISION_H_