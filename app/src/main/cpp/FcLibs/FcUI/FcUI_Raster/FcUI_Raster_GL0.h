#ifndef _FCUI_RASTER_GL0_H_
#define _FCUI_RASTER_GL0_H_



#include "FcUI/FcUI_View.h"
#include "FcUI/FcUI_Memory.h"
#include "FcUI/FcUI_Algo.h"


typedef struct _FcUI_Raster_GL0_t {
	size_t							mNumberDrawElement;
	FcUI_View_Info_t*				mDrawElement2Info;
	FcUI_Window_t*					mWindow;
	FcUI_View_t*					mView;
	FcUI_Config_t*					mType;
	FcUI_Memory_t*					mMemory;


}FcUI_Raster_GL0_t;

FCUIDEF FcError_t FcUI_Raster_GL0(FcUI_Raster_GL0_t* pRaster, FcUI_View_t* pView, FcUI_Window_t* pWindow, FcUI_Config_t* pType);
FCUIDEF FcError_t FcUI_Raster_GL0_Graphics_Render(void* pRaster, FcWindow_t* pWindow);
FCUIDEF FcError_t FcUI_Raster_GL0_free(FcUI_Raster_GL0_t* pRaster);


FCUIDEF FcError_t FcUI_Raster_GL0(FcUI_Raster_GL0_t* pRaster, FcUI_View_t* pView, FcUI_Window_t* pWindow, FcUI_Config_t* pType) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster && pView && pWindow), FCUI_ERROR_PARAMETERS);
	memset(pRaster, 0, sizeof(*pRaster));


	pRaster->mType					= pType;
	pRaster->mView					= pView;
	pRaster->mWindow				= pWindow;
	pRaster->mDrawElement2Info		= pView->mData.mGraphics_GL_0.mDrawElement2Info;
	pRaster->mNumberDrawElement		= pView->mData.mGraphics_GL_0.mNumberObjects;

gError:
	return mError;
}

FCUIDEF bool pointInTriangle(FcVec2i64_t p0, FcVec2i64_t p1, FcVec2i64_t p2, FcVec2i64_t p)
{
	ptrdiff_t s = (p0.m[0] - p2.m[0]) * (p.m[1] - p2.m[1]) - (p0.m[1] - p2.m[1]) * (p.m[0] - p2.m[0]);
	ptrdiff_t t = (p1.m[0] - p0.m[0]) * (p.m[1] - p0.m[1]) - (p1.m[1] - p0.m[1]) * (p.m[0] - p0.m[0]);

	if ((s < 0) != (t < 0) && s != 0 && t != 0)
		return false;

	ptrdiff_t d = (p2.m[0] - p1.m[0]) * (p.m[1] - p1.m[1]) - (p2.m[1] - p1.m[1]) * (p.m[0] - p1.m[0]);
	return d == 0 || (d < 0) == (s + t <= 0);
}

FCUIDEF bool pointInRectangle(FcVec2i64_t a[4], FcVec2i64_t p) {
	if (pointInTriangle(a[0], a[1], a[2], p)) return true;
	if (pointInTriangle(a[0], a[2], a[3], p)) return true;
	return false;
}

FCUIDEF bool isInsidePolygon(FcVec2i64_t pPoligon[4], size_t lengthPoligon, FcVec2i64_t mouseXY) {
	bool c = false;

	for (size_t i = 1, j = 0; i < lengthPoligon; i++, j++) {
		ptrdiff_t ix = pPoligon[i].m[0];
		ptrdiff_t iy = pPoligon[i].m[1];
		ptrdiff_t jx = pPoligon[j].m[0];
		ptrdiff_t jy = pPoligon[j].m[1];
		ptrdiff_t iySide = (iy > mouseXY.m[1]);
		ptrdiff_t jySide = (jy > mouseXY.m[1]);

		if (iySide != jySide) {
			ptrdiff_t intersectX = (jx - ix) * (mouseXY.m[1] - iy) / (jy - iy) + ix;
			if (mouseXY.m[0] < intersectX)
				c = !c;
		}
	}
	return c;
}

FCUIDEF bool IsPointInPolygon(FcVec2i64_t p[5], FcVec2i64_t point)
{
	bool result = false;
	int j = 4 - 1;
	for (int i = 0; i < 4; i++) {
		if ((p[i].m[1] < point.m[1] && p[j].m[1] >= point.m[1] || p[j].m[1] < point.m[1] && p[i].m[1] >= point.m[1]) &&
			(p[i].m[0] + (point.m[1] - p[i].m[1]) / (p[j].m[1] - p[i].m[1]) * (p[j].m[0] - p[i].m[0]) < point.m[0]))
			result = !result;
		j = i;
	}
	return result;
}

FCUIDEF FcError_t FcUI_Raster_GL0_Graphics_Render(void* pRaster, FcWindow_t* pWindow) {
	size_t i, j, mX, mY;
	FcVec2f_t p0, p1, p2, p3;
	FcUI_Raster_GL0_t* mRaster;
	const FcPlatform_GL_t *pPlatform_GL;
	FcVec2i64_t mPoligon[8][2];
	FcError_t mError = FCUI_ERROR_NOERROR;
	mRaster = (FcUI_Raster_GL0_t*)pRaster;
	FCUISAFECALL(mError, (mRaster), FCUI_ERROR_PARAMETERS);
	pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
	mX = FcWindow_getMouse_X(pWindow);
	mY = FcWindow_getMouse_Y(pWindow);

	//for (i = 0; i < mRaster->mNumberDrawElement; i++) {
	//	mPoligon[0][0] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x0, mRaster->mDrawElement2Info[i].mBBOX_y0);
	//	mPoligon[0][1] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x1, mRaster->mDrawElement2Info[i].mBBOX_y0);
	//	mPoligon[1][0] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x1, mRaster->mDrawElement2Info[i].mBBOX_y0);
	//	mPoligon[1][1] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x1, mRaster->mDrawElement2Info[i].mBBOX_y1);
	//	mPoligon[2][0] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x1, mRaster->mDrawElement2Info[i].mBBOX_y1);
	//	mPoligon[2][1] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x0, mRaster->mDrawElement2Info[i].mBBOX_y1);
	//	mPoligon[3][0] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x0, mRaster->mDrawElement2Info[i].mBBOX_y1);
	//	mPoligon[3][1] = FcVec2i64(mRaster->mDrawElement2Info[i].mBBOX_x0, mRaster->mDrawElement2Info[i].mBBOX_y0);

	//	if (FcUI_Algo_PointInPoligon_i64(FcVec2i64(mX, mY), mPoligon, 4)) {
	//		mRaster->mDrawElement2Info[i].mFlags = FCUI_VIEW_OBJECTS_SELECT;
	//		printf("%d %d\n", mX, mY);
	//	}
	//}
	//FcWindow_getMouse_X(pWindow)
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Raster_GL0_free(FcUI_Raster_GL0_t* pRaster) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pRaster), FCUI_ERROR_PARAMETERS);
	FCUISAFECALLF(mError, FcUI_Memory_free(&pRaster->mMemory));
	memset(pRaster, 0, sizeof(*pRaster));
gError:
	return mError;
}

#endif //_FCUI_RASTER_GL0_H_