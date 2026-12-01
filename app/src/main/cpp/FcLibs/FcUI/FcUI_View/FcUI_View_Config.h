#ifndef _FCUI_VIEW_CONFIG_H_

#include "FcUI/FcUI_Setting.h"

typedef struct _FcUI_View_Raster_getInfo_curve2_t {
    size_t              mCurrent_ID;
    size_t              mBBOX_x0;
    size_t              mBBOX_y0;

    size_t              mNumberObjects;
    size_t              mNumberSimpleGlyph;
    size_t              mNumberCurve;

    ptrdiff_t           mBBox_xMin;
    ptrdiff_t           mBBox_yMin;
    ptrdiff_t           mBBox_xMax;
    ptrdiff_t           mBBox_yMax;

    ptrdiff_t           mGlyph_xMin;
    ptrdiff_t           mGlyph_yMin;
    ptrdiff_t           mGlyph_xMax;
    ptrdiff_t           mGlyph_yMax;

    ptrdiff_t           mGlyph_Width;

    size_t              mAdvanceWidth;
    size_t              mAscenderScale;
    size_t              mDescenderScale;
    size_t              mLeftSideBearing;
    size_t              mLineHeight;
    size_t              mRightSideBearing;
    size_t              mX;
    size_t              mY;
}FcUI_View_Raster_getInfo_curve2_t;

typedef struct _FcUI_View_Raster_getInfo_curve_length_t {
    size_t mNumberObjects;
    size_t mNumberSimpleGlyph;
    size_t mNuberCurve;
    size_t mNumberPoints;
}FcUI_View_Raster_getInfo_curve_length_t;

#define _FCUI_VIEW_CONFIG_H_
#endif //_FCUI_VIEW_CONFIG_H_