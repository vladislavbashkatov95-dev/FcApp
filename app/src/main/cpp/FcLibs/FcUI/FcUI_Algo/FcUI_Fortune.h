#ifndef _FCUI_FORTUNE_H_
#define _FCUI_FORTUNE_H_

#include "FcUI_Setting.h"
#include "FcUI_Config.h"

#include "FcUI_Line.h"

typedef struct _FcUI_Fortune_t {



}FcUI_Fortune_t;

typedef struct _FcUI_Circle_t{
	FcVec4f_t mP;
	float mRadius;
}FcUI_Circle_t;

typedef struct _FcUI_Triangle_t {
	FcVec4f_t mP0;
	FcVec4f_t mP1;
	FcVec4f_t mP2;
}FcUI_Triangle_t;

typedef struct _FcUI_Edge_t{
	FcVec4f_t mP0;
	FcVec4f_t mP1;
}FcUI_Edge_t;

typedef struct _FcUI_Triangulation_t {
	size_t mNumberTriangles;
	FcUI_Triangle_t* mTriangles;
}FcUI_Triangulation_t;

typedef  struct _FcUI_Triangulation_greedy_t {
	size_t mNumberLines;
	FcVec2i32_t mLines[1][2];
}FcUI_Triangulation_greedy_t;

FCUIDEF FcUI_Triangle_t FcUI_Triangle(FcVec4f_t* pPoint0, FcVec4f_t* pPoint1, FcVec4f_t* pPoint2){
	FcUI_Triangle_t mTriangle = { *pPoint0, *pPoint1, *pPoint2 };
	return mTriangle;
}

FCUIDEF bool FcUI_Edge_equal(FcUI_Edge_t* pEdge0, FcUI_Edge_t* pEdge1){
	if (pEdge0->mP0.m[0] == pEdge1->mP0.m[0] &&
		pEdge0->mP0.m[1] == pEdge1->mP0.m[1] &&
		pEdge0->mP0.m[2] == pEdge1->mP0.m[2] &&
		pEdge0->mP0.m[3] == pEdge1->mP0.m[3] &&
		pEdge0->mP1.m[0] == pEdge1->mP1.m[0] &&
		pEdge0->mP1.m[1] == pEdge1->mP1.m[1] &&
		pEdge0->mP1.m[2] == pEdge1->mP1.m[2] &&
		pEdge0->mP1.m[3] == pEdge1->mP1.m[3]){
			return true;
		}
		return false;
}

FCUIDEF bool FcUI_Edge_inverse_equal(FcUI_Edge_t* pEdge0, FcUI_Edge_t* pEdge1){
	if (pEdge0->mP1.m[0] == pEdge1->mP0.m[0] &&
		pEdge0->mP1.m[1] == pEdge1->mP0.m[1] &&
		pEdge0->mP1.m[2] == pEdge1->mP0.m[2] &&
		pEdge0->mP1.m[3] == pEdge1->mP0.m[3] &&
		pEdge0->mP0.m[0] == pEdge1->mP1.m[0] &&
		pEdge0->mP0.m[1] == pEdge1->mP1.m[1] &&
		pEdge0->mP0.m[2] == pEdge1->mP1.m[2] &&
		pEdge0->mP0.m[3] == pEdge1->mP1.m[3]){
			return true;
		}
		return false;
}

FCUIDEF FcUI_Error_t FcUI_Fortune(FcUI_Fortune_t* pFortune, FcVec2f_t* pPoints, size_t mNumberPoints);
FCUIDEF FcUI_Error_t FcUI_Fortune_free(FcUI_Fortune_t* pFortune);

FCUIDEF FcUI_Error_t FcUI_Triangulation(FcUI_Triangulation_t* pTriangulation, FcVec4f_t* pPoints, size_t mNumberPoints);
FCUIDEF FcUI_Circle_t FcUI_Triangulation_circle(FcVec4f_t (*pPoints)[3]);
FCUIDEF FcUI_Error_t FcUI_Triangulation_free(FcUI_Triangulation_t* pTriangulation);

FCUIDEF FcUI_Error_t FcUI_Triangulation(FcUI_Triangulation_t* pTriangulation, FcVec4f_t* pPoints, size_t mNumberPoints) {
	size_t i, j, k, z;
	float mY_min, mY_max, mX_min, mX_max, x0, y0, x1, x2, x3, y1, y2, y3, mRadius;
	FcVec4f_t mVec;
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	if (!pTriangulation && !pPoints) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}
	for (i = 0; i < mNumberPoints; i++) {
		for (j = 0; j < mNumberPoints; j++) {
			for (k = 0; k < mNumberPoints; k++) {
				if (i != j && i != k && j != k) {
					x1 = pPoints[i].m[0];
					y1 = pPoints[i].m[1];
					x2 = pPoints[j].m[0];
					y2 = pPoints[j].m[1];
					x3 = pPoints[k].m[0];
					y3 = pPoints[k].m[1];
					x0 = -0.5 * (y1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + y2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + y3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
					y0 = 0.5 * (x1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + x2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + x3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
					mRadius = sqrt((x0 - x2) * (x0 - x2) + (y0 - y2) * (y0 - y2));
					for (z = 0; z < mNumberPoints; z++) {
						if (z != i && z != k && z != j) {
							mVec.m[0] = pPoints[z].m[0] - x0;
							mVec.m[1] = pPoints[z].m[1] - y0;
							if (sqrt(mVec.m[0] * mVec.m[0] + mVec.m[1] * mVec.m[1]) <= mRadius) {
								break;
							}
						}
					}
					if (z == mNumberPoints) {
						pTriangulation->mNumberTriangles++;
						pTriangulation->mTriangles = (FcUI_Triangle_t*)realloc(pTriangulation->mTriangles, pTriangulation->mNumberTriangles * sizeof(FcUI_Triangle_t));
						pTriangulation->mTriangles[pTriangulation->mNumberTriangles - 1] = { {x1, y1, 0, 1}, {x2, y2, 0, 1}, {x3, y3, 0, 1} };
					}
				}
			}
		}
	}
gError:

	return mError;
}


FCUIDEF bool FcUI_Triangulation_LegalizeEdge(FcUI_Triangle_t pTriangle, FcVec4f_t point){
	float x, y, x0, y0, x1, x2, x3, y1, y2, y3, mRadius;

	x1 = pTriangle.mP0.m[0];
	y1 = pTriangle.mP0.m[1];
	x2 = pTriangle.mP1.m[0];
	y2 = pTriangle.mP1.m[1];
	x3 = pTriangle.mP2.m[0];
	y3 = pTriangle.mP2.m[1];

	x0 = -0.5 * (y1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + y2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + y3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
	y0 =  0.5 * (x1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + x2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + x3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
	mRadius = sqrt((x0 - x2) * (x0 - x2) + (y0 - y2) * (y0 - y2));

	x = point.m[0] - x0;
	y = point.m[1] - y0;

	if (sqrt(x * x + y * y) <= mRadius){
		return false;
	}
	return true;
}

FCUIDEF FcVec4f_t FcUI_Triangulation_Intersect(FcVec4f_t p1, FcVec4f_t p2, FcVec4f_t p3, FcVec4f_t p4) {
  float  x1 = p1.m[0];
  float  y1 = p1.m[1];
  float  x2 = p2.m[0];
  float  y2 = p2.m[1];
  float  x3 = p3.m[0];
  float  y3 = p3.m[1];
  float  x4 = p4.m[0];
  float  y4 = p4.m[1];

  if ((x1 == x2 && y1 == y2) || (x3 == x4 && y3 == y4)) {
    return FcVec4f(NAN, NAN, NAN, NAN);
  }

  float denominator = ((y4 - y3) * (x2 - x1) - (x4 - x3) * (y2 - y1));

  if (denominator == 0) {
    return FcVec4f(NAN, NAN, NAN, NAN);
  }

  float ua = ((x4 - x3) * (y1 - y3) - (y4 - y3) * (x1 - x3)) / denominator;
  float ub = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denominator;
  float x = x1 + ua * (x2 - x1);
  float y = y1 + ua * (y2 - y1);

  return FcVec4f(x, y, 0, 1);
}

FCUIDEF FcUI_Error_t addVertex(FcVec4f_t vertex, FcUI_Triangulation_t* pTriangulation) {
	size_t i, j, k, mNumberEdges;
  	FcUI_Edge_t* mEdges = NULL;
	FcUI_Edge_t* mUniqueEdges = NULL;
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	mNumberEdges = 0;
	for (i = 0; i < pTriangulation->mNumberTriangles; i++){
		if (!FcUI_Triangulation_LegalizeEdge(pTriangulation->mTriangles[i], vertex)){
			mNumberEdges += 3;
			mEdges = (FcUI_Edge_t*)realloc(mEdges, mNumberEdges * sizeof(FcUI_Edge_t));
			if (!mEdges) {
				mError = FCUI_ERROR_OOM;
				goto gError;
			}
			mEdges[mNumberEdges - 1] = {pTriangulation->mTriangles[i].mP0, pTriangulation->mTriangles[i].mP1};
			mEdges[mNumberEdges - 2] = {pTriangulation->mTriangles[i].mP1, pTriangulation->mTriangles[i].mP2};
			mEdges[mNumberEdges - 3] = {pTriangulation->mTriangles[i].mP2, pTriangulation->mTriangles[i].mP0};
		}
	}

    mUniqueEdges = (FcUI_Edge_t*)malloc(mNumberEdges * sizeof(FcUI_Edge_t));
	if (!mUniqueEdges) {
		mError = FCUI_ERROR_OOM;
		goto gError;
	}
    for (i = k = 0; i < mNumberEdges; ++i) {
      FcUI_Edge_t edge1 = mEdges[i];
      bool unique = true;

      for (j = 0; j < mNumberEdges; ++j) {
        if (i == j)
          continue;
        FcUI_Edge_t edge2 = mEdges[j];
        if (FcUI_Edge_equal(&edge1, &edge2) || FcUI_Edge_inverse_equal(&edge1, &edge2)) {
          unique = false;
          break;
        }
      }

      if (unique){
        mUniqueEdges[k] = edge1;
		k++;
	  }
    }
	pTriangulation->mTriangles = (FcUI_Triangle_t*) realloc(pTriangulation->mTriangles, (pTriangulation->mNumberTriangles + k) * sizeof(FcUI_Triangle_t));
	if (!pTriangulation->mTriangles){
		mError = FCUI_ERROR_OOM;
		goto gError;
	}
	for (i = 0; i < k; i++){
		pTriangulation->mTriangles[pTriangulation->mNumberTriangles] = FcUI_Triangle(&mUniqueEdges[i].mP0, &mUniqueEdges[i].mP1, &vertex);
		pTriangulation->mNumberTriangles++;
	}



gError:
  free(mEdges);
  free(mUniqueEdges);
  return mError;
};

FCUIDEF FcUI_Error_t FcUI_Triangulation_d(FcUI_Triangulation_t* pTriangulation, FcVec4f_t* pPoints, size_t mNumberPoints) {
	size_t i, j, k, z;
	float mY_min, mY_max, mX_min, mX_max, x0, y0, x1, x2, x3, y1, y2, y3, dx, dy, mRadius;
	FcVec4f_t mVec, v0, v1, v2;
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	if (!pTriangulation && !pPoints) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}
	mX_min = FLT_MAX;
	mX_max = FLT_MIN;
	mY_min = FLT_MAX;
	mY_max = FLT_MIN;
	for (i = 0 ; i < mNumberPoints; i++){
		for (j = i; j < mNumberPoints; j++){
			if (pPoints[j].m[0] < pPoints[i].m[0]){
				pPoints[j] = pPoints[i];
			}
		}
		mX_min = min(mX_min, pPoints[i].m[0]);
		mX_max = max(mX_max, pPoints[i].m[0]);
		mY_min = min(mY_min, pPoints[i].m[1]);
		mY_max = max(mY_max, pPoints[i].m[1]);
	}
	dx = (mX_max - mX_min) * 10;
	dy = (mY_max - mY_min) * 10;

	v0 = FcVec4f(mX_min - dx, mY_min - dy * 3, 0, 1);
	v1 = FcVec4f(mX_min - dx, mY_max + dy, 0, 1);
	v2 = FcVec4f(mX_max + dx * 3, mY_max + dy, 0, 1);

	pTriangulation->mNumberTriangles = 1;
	pTriangulation->mTriangles = (FcUI_Triangle_t*)malloc(sizeof(FcUI_Triangle_t));
	if (!pTriangulation->mTriangles) {
		mError = FCUI_ERROR_OOM;
		goto gError;
	}
	pTriangulation->mTriangles->mP0 = v0;
	pTriangulation->mTriangles->mP1 = v1;
	pTriangulation->mTriangles->mP2 = v2;

	for (i = 0; i < mNumberPoints; i++){
		mError = addVertex(pPoints[i], pTriangulation);
		if (mError)
		goto gError;
	}

	/*for (i = 0; i < pTriangulation->mNumberTriangles; i++){
		if (FcVec4f_equal(pTriangulation->mTriangles[i].mP0, v0) ||
			FcVec4f_equal(pTriangulation->mTriangles[i].mP1, v1) ||
			FcVec4f_equal(pTriangulation->mTriangles[i].mP2, v2) ||
		
		){

		}

	}*/
gError:
	if (mError) {
		pTriangulation->mNumberTriangles = 0;
		free(pTriangulation->mTriangles);
	}
	return mError;
}

FCUIDEF void FcUI_Triangulation_free_d(FcUI_Triangulation_t* pTriangulation){
	if (pTriangulation) free(pTriangulation->mTriangles);
}

FCUIDEF FcUI_Circle_t FcUI_Triangulation_circle(FcVec4f_t (*pPoints)[3], float z, float w){
	FcUI_Circle_t mCircle;
	float x1 = (*pPoints)[0].m[0];
	float y1 = (*pPoints)[0].m[1];
	float x2 = (*pPoints)[1].m[0];
	float y2 = (*pPoints)[1].m[1];
	float x3 = (*pPoints)[2].m[0];
	float y3 = (*pPoints)[2].m[1];
	mCircle.mP.m[0] = -0.5 * (y1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + y2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + y3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
	mCircle.mP.m[1] = 0.5 * (x1 * (x2 * x2 - x3 * x3 + y2 * y2 - y3 * y3) + x2 * (-x1 * x1 + x3 * x3 - y1 * y1 + y3 * y3) + x3 * (x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2)) / (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
	mCircle.mP.m[2] = z;
	mCircle.mP.m[3] = w;
	mCircle.mRadius = sqrt((mCircle.mP.m[0] - x2) * (mCircle.mP.m[0] - x2) + (mCircle.mP.m[1] - y2) * (mCircle.mP.m[1] - y2));
	return mCircle;
}

FCUIDEF void FcUI_Triangulation_circle_draw(FcUI_Circle_t circle, FcVec4f_t* pPoints, size_t length, float z, float w){

    for (ptrdiff_t i = 0; i < length; i++){
        pPoints[i] = FcVec4f(circle.mP.m[0] + circle.mRadius * sin(2 * i * M_PI / length), circle.mP.m[1] + circle.mRadius * cos(2 * i * M_PI / length), z, w);

    }


}

FCUIDEF FcUI_Error_t FcUI_Triangulation_free(FcUI_Triangulation_t* pTriangulation) {

	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	if (!pTriangulation) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}
	free(pTriangulation->mTriangles);
gError:
	return mError;
}


FCUIDEF FcUI_Error_t FcUI_Triangulation_greedy(FcUI_Triangulation_greedy_t** pTriangulation, FcVec2i32_t* pPoints, size_t mNumberPoints);
FCUIDEF FcUI_Error_t FcUI_Triangulation_greedy_free(FcUI_Triangulation_greedy_t** pTriangulation);

FCUIDEF FcUI_Error_t FcUI_Triangulation_Image_g(FcImage_RGBA_t** pImage, FcUI_Triangulation_greedy_t* pTriangulation, size_t mWidth, size_t mHeight);
FCUIDEF FcUI_Error_t FcUI_Triangulation_Image_g_free(FcImage_RGBA_t** pImage);

FCUIDEF FcUI_Error_t FcUI_Voronoi_Image(FcImage_RGBA_t** pImage, FcVec4f_t* pPoints, size_t mNumberPoints, size_t mWidth, size_t mHeight);
FCUIDEF FcUI_Error_t FcUI_Voronoi_Image_free(FcImage_RGBA_t** pImage);

FCUIDEF FcUI_Error_t FcUI_Triangulation_greedy(FcUI_Triangulation_greedy_t** pTriangulation, FcVec2i32_t* pPoints, size_t mNumberPoints) {
	FcVec2i32_t(*mLines)[2];
	FcVec2i32_t mTmp[2];
	size_t i, j, k, mOffset;
	bool mIntersec;
	FcUI_Error_t mError;
	mError = FCUI_ERROR_NOERROR;
	mLines = NULL;
	FCUISAFECALL(mError, (pTriangulation && pPoints), FCUI_ERROR_PARAMETERS);
	mLines = (FcVec2i32_t(*)[2]) malloc(mNumberPoints * mNumberPoints * sizeof(FcVec2i32_t[2]));
	FCUISAFECALL(mError, mLines, FCUI_ERROR_OOM);

	for (mOffset = i = 0; i < mNumberPoints; i++) {
		for (j = i + 1; j < mNumberPoints; j++) {
			mLines[mOffset][0] = pPoints[i];
			mLines[mOffset][1] = pPoints[j];
			mOffset++;
		}
	}
	for (i = 0; i < mOffset; i++) {
		for (j = i; j < mOffset; j++) {
			if (((mLines[i][0].m[0] - mLines[i][1].m[0]) * (mLines[i][0].m[0] - mLines[i][1].m[0]) +
				(mLines[i][0].m[1] - mLines[i][1].m[1]) * (mLines[i][0].m[1] - mLines[i][1].m[1])) > 
				((mLines[j][0].m[0] - mLines[j][1].m[0]) * (mLines[j][0].m[0] - mLines[j][1].m[0]) +
				(mLines[j][0].m[1] - mLines[j][1].m[1]) * (mLines[j][0].m[1] - mLines[j][1].m[1]))) {
				FcVec2i32_t mTmp[2] = { {mLines[i][0].m[0], mLines[i][0].m[1]}, {mLines[i][1].m[0], mLines[i][1].m[1]} };
				mLines[i][0] = mLines[j][0];
				mLines[i][1] = mLines[j][1];
				mLines[j][0] = mTmp[0];
				mLines[j][1] = mTmp[1];
			}
		}
	}

	*pTriangulation = (FcUI_Triangulation_greedy_t*)malloc(sizeof(**pTriangulation) + 1 * sizeof(FcVec2i32_t[2]));
	FCUISAFECALL(mError, *pTriangulation, FCUI_ERROR_OOM);
	for (k = i = 0; i < mOffset; i++) {
		mIntersec = false;
		for (j = 0; j < k; j++) {
				if (FcUI_Line_properIntersection(mLines[i][0], mLines[i][1], (*pTriangulation)->mLines[j][0], (*pTriangulation)->mLines[j][1])) {
					mIntersec = true;
				}
		}
		if (!mIntersec) {
			(*pTriangulation)->mLines[k][0] = mLines[i][0];
			(*pTriangulation)->mLines[k][1] = mLines[i][1];
			k++;
			*pTriangulation = (FcUI_Triangulation_greedy_t*)realloc(*pTriangulation, sizeof(**pTriangulation) + k * sizeof(FcVec2i32_t[2]));
			FCUISAFECALL(mError, *pTriangulation, FCUI_ERROR_OOM);
		}
	}
	(*pTriangulation)->mNumberLines = k;

gError:
	free(mLines);
	return mError;
}

FCUIDEF FcUI_Error_t FcUI_Triangulation_greedy_free(FcUI_Triangulation_greedy_t** pTriangulation) {
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pTriangulation), FCUI_ERROR_PARAMETERS);
	free(*pTriangulation);
	*pTriangulation = NULL;
gError:
	return mError;
}

FCUIDEF FcUI_Error_t FcUI_Triangulation_Image_g(FcImage_RGBA_t** pImage, FcUI_Triangulation_greedy_t* pTriangulation, size_t mWidth, size_t mHeight) {
	size_t i;
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	uint8_t mColor[4] = { 255, 255, 255, 255 };
	FCUISAFECALL(mError, (pImage && pTriangulation), FCUI_ERROR_PARAMETERS);
	*pImage = FcImage_RGBA(mWidth, mHeight);
	FCUISAFECALL(mError, *pImage, FCUI_ERROR_OOM);

	for (i = 0; i < pTriangulation->mNumberLines; i++) {
		FcUI_Raster_Line_2t((*pImage)->mData, (*pImage)->mWidth, (*pImage)->mHeight, pTriangulation->mLines[i][0].m[0], pTriangulation->mLines[i][0].m[1], pTriangulation->mLines[i][1].m[0], pTriangulation->mLines[i][1].m[1], mColor);
	}

gError:
	return mError;
}

FCUIDEF FcUI_Error_t FcUI_Triangulation_Image_g_free(FcImage_RGBA_t** pImage) {
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pImage), FCUI_ERROR_PARAMETERS);
	FcImage_RGBA_free(*pImage);
	*pImage = NULL;
gError:
	return mError;
}


FCUIDEF FcUI_Error_t FcUI_Voronoi_Image(FcImage_RGBA_t** pImage, FcVec2i32_t* pPoints, size_t mNumberPoints, size_t mWidth, size_t mHeight){
	size_t i, j, m;
	int32_t mDistance, mDx, mDy, x, y;
	uint8_t (*mImage)[4];
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pImage && pPoints), FCUI_ERROR_PARAMETERS);
	*pImage = FcImage_RGBA(mWidth, mHeight);
	FCUISAFECALL(mError, *pImage, FCUI_ERROR_OOM);
	mImage = (*pImage)->mData;
	for (y = 0; y < mHeight; y++){
		for (x = 0, mDistance = INT_MAX, j = 0; x < mWidth; x++, j = 0, mDistance = INT_MAX){
			for (i = 0; i < mNumberPoints; i++){
				mDx = pPoints[i].m_i[0] - x;
				mDy = pPoints[i].m_i[1] - y;
				if (mDistance > (mDx * mDx + mDy * mDy)) {
					mDistance = (mDx * mDx + mDy * mDy);
					j = i + 1;
				}
			}
			for (i = 0; i < 4; i++)
				mImage[y * mWidth + x][i] = ((0xffffff / mNumberPoints * j) >> i * 8) & 255;
		}
	}
	for (i = 0; i < mNumberPoints; i++) 
		for (y = -4 + pPoints[i].m_i[1]; y <= pPoints[i].m_i[1] + 4; y++) 
			for (x = -4 + pPoints[i].m_i[0]; x <= pPoints[i].m_i[0] + 4; x++) 
				for (j = 0, m = y * mWidth + x; j < 4; j++)
					if (m < mWidth * mHeight)
						mImage[m][j] = 0;


	(*pImage)->mHeight = mHeight;
	(*pImage)->mWidth = mWidth;
gError:
	return mError;
}

FCUIDEF FcUI_Error_t FcUI_Voronoi_Image_free(FcImage_RGBA_t** pImage){
	FcUI_Error_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pImage), FCUI_ERROR_PARAMETERS);
	FcImage_RGBA_free(*pImage);
	*pImage = NULL;
gError:
	return mError;
}
#endif //_FCUI_FORTUNE_H_