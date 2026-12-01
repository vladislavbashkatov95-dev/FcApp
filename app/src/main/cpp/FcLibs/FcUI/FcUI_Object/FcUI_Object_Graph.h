#ifndef _FCUI_OBJECT_GRAPH_H_
#define _FCUI_OBJECT_GRAPH_H_



#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Config/FcUI_Config_Setting.h"
#include "FcUI/FcUI_Algo/FcUI_Rectangle.h"

enum {
    FCUI_ACTIVITY_GRAPH_DEFAULT,
    FCUI_ACTIVITY_GRAPH_INPUT_SELECT,
    FCUI_ACTIVITY_GRAPH_INPUT_CLOSE
};

enum {
    FCUI_TYPE_GRAPH_FLOAT,
    FCUI_TYPE_GRAPH_INTEGER,
    FCUI_TYPE_GRAPH_SHORT
};

typedef size_t FcUI_Type_Graph_GL0_t;
typedef size_t FcUI_Activity_Graph_GL0_t;

typedef struct _FcUI_Object_Graph_t {
    size_t mID;
    size_t mType;
    ptrdiff_t mX;
    ptrdiff_t mY;
    ptrdiff_t mCurrentValue;
    ptrdiff_t mMinValue;
    ptrdiff_t mMaxValue;
    size_t mHeight;
    size_t mWidth;

    uint32_t mDefaultColor;
    uint32_t mSelectColor;
    uint32_t mTextColor;
    _TCHAR   mText[32];
    FCUICALLBACKPROC mCallback;
    FcUI_Type_Graph_GL0_t mGraphType;
    size_t mGraphLength;
    void* mGraphData;
    void* mData;
} FcUI_Object_Graph_t;


typedef struct _FcUI_Graph_t {
    size_t                      mID;
    FcUI_Activity_Graph_GL0_t   mStatus;
    FcUI_Type_Graph_GL0_t       mGraphType;
    ptrdiff_t                   mX;
    ptrdiff_t                   mY;
    size_t                      mWidth;
    size_t                      mHeight;
    size_t                      mGraphWidth;
    size_t                      mGraphHeight;
    size_t                      mFontHeight;
    uint32_t                    mDefaultColor;
    uint32_t                    mSelectColor;
    uint32_t                    mTextColor;
    FCUICALLBACKPROC            mCallback;
    size_t                      mOffsetVertexStart;
    size_t                      mOffsetVertexEnd;
    _TCHAR                      mText[32];
    size_t                      mGraphLength;
    void*                       mData;

    void*                       mGraphData;
} FcUI_Graph_t;

FCUIDEF FcError_t FcUI_Graph(FcUI_Object_Graph_t* pObject, FcUI_Graph_t* pGraph) {
    size_t i;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pObject && pGraph), FCUI_ERROR_PARAMETERS);
    pGraph->mID = pObject->mID;
    pGraph->mStatus = FCUI_ACTIVITY_SLIDER_DEFAULT;
    pGraph->mX = pObject->mX;
    pGraph->mY = pObject->mY;
    pGraph->mWidth = pObject->mWidth;
    pGraph->mHeight = pObject->mHeight;
    pGraph->mDefaultColor = pObject->mDefaultColor;
    pGraph->mTextColor = pObject->mTextColor;
    pGraph->mSelectColor = pObject->mSelectColor;
    pGraph->mCallback = pObject->mCallback;
    pGraph->mData = pObject->mData;
    pGraph->mFontHeight = pGraph->mFontHeight;
    i = sizeof(pGraph->mText) / sizeof(pGraph->mText[0]);
    _tcsncpy(pGraph->mText, pObject->mText, i - 1);
    pGraph->mText[i - 1] = _T('\0');
   
    pGraph->mGraphLength    = pObject->mGraphLength;
    pGraph->mGraphData      = pObject->mGraphData;
    pGraph->mGraphType      = pObject->mGraphType;
    pGraph->mGraphWidth     = pGraph->mWidth * 0.85;
    pGraph->mGraphHeight    = pGraph->mHeight * 0.85;

gError:
    return mError;
}

FCUIDEF size_t FcUI_Graph_Rectangle_Array_v2f_GL_0(FcUI_Graph_t* pGraph, FcUI_Font_t* pFont, FcUI_View_Vertex_Array_Info_GL0_t* pData) {
    size_t i, mNumberRect = 1;
    float (*mVertex)[6][3][4];;
    size_t offsetVertex;
    ptrdiff_t curX;
    ptrdiff_t curY;
    const _TCHAR* mText;
    uint32_t defaultColor;
    uint32_t textColor;
    uint8_t bg_color[4];
    uint8_t fg_color[4];
    ptrdiff_t startX, startGraphX;
    ptrdiff_t startY, startGraphY;
    ptrdiff_t mFontHeight;
    ptrdiff_t bboxX0;
    ptrdiff_t bboxX1;
    ptrdiff_t bboxY0;
    ptrdiff_t bboxY1;
    size_t imageWidth;
    size_t imageHeight;
    ptrdiff_t mTextWidth;
    FCUISAFECALL(mNumberRect, (pGraph && pFont), 0);

    mText = pGraph->mText;
    defaultColor = pGraph->mDefaultColor;
    textColor = pGraph->mTextColor;
    bg_color[0] = (uint8_t)(defaultColor & 0xFF);
    bg_color[1] = (uint8_t)((defaultColor >> 8) & 0xFF);
    bg_color[2] = (uint8_t)((defaultColor >> 16) & 0xFF);
    bg_color[3] = (uint8_t)((defaultColor >> 24) & 0xFF);
    fg_color[0] = (uint8_t)(textColor & 0xFF);
    fg_color[1] = (uint8_t)((textColor >> 8) & 0xFF);
    fg_color[2] = (uint8_t)((textColor >> 16) & 0xFF);
    fg_color[3] = 0;
    startX = pGraph->mX - pGraph->mWidth / 2;
    startY = pGraph->mY - pGraph->mHeight / 2;
    startGraphX = pGraph->mX - pGraph->mGraphWidth / 2;
    startGraphY = pGraph->mY - pGraph->mGraphHeight / 2;

    mFontHeight = pGraph->mFontHeight / 4;

    mTextWidth = FcUI_Font_getTextWidth(pFont, mText, mFontHeight) * 2;

    bboxX0 = startX + (pGraph->mWidth - mTextWidth) / 2;
    bboxX1 = startX + (pGraph->mWidth) / 2;
    bboxY0 = startY;
    bboxY1 = startY + (pGraph->mHeight);
    imageWidth = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mWidth : 0;
    imageHeight = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mHeight : 0;

    FCUISAFECALL(mNumberRect, (pData), mNumberRect + _tcslen(mText));

    mVertex = pData->mVertex;
    offsetVertex = pData->mOffsetVertex;


    curX = startX + (pGraph->mWidth - mTextWidth) / 2;
    curY = startY + (pGraph->mHeight - mFontHeight);

    //pGraph->mGraphData;

    _FcUI_RectangleGL_Array_vct_i_v4f(
        &mVertex[offsetVertex], 0, 0, 512, 1, 512, 1,
        startGraphX, startGraphY, pGraph->mGraphWidth, pGraph->mGraphHeight, bg_color
    );
    offsetVertex++;

    for (i = 0; mText[i]; i++) {
        if (!FcUI_Rectangle_setGlyph(
            mVertex, &offsetVertex,
            pFont, imageWidth, imageHeight,
            bboxX0, bboxY0, bboxX1, bboxY1,
            &curX, &curY, mFontHeight, fg_color, mText[i]
        )) {
            break;
        }
        mNumberRect++;
    }

    pData->mOffsetVertex = offsetVertex;
gError:
    return mNumberRect;
}

FCUIDEF size_t FcUI_Graph_getNumberRectangle_Array(FcUI_Graph_t* pGraph, FcUI_Font_t* pFont, FcUI_Config_Setting_e config) {
    switch (config) {
    case FCUI_CONFIG_GRAPHICS_GL_0:
        return FcUI_Graph_Rectangle_Array_v2f_GL_0(pGraph, pFont, NULL);
    case FCUI_CONFIG_NONE:
    default:
        break;
    }
    return 0;
}

FCUIDEF size_t FcUI_Graph_setDataRectangle_Array(FcUI_Graph_t* pGraph, FcUI_Font_t* pFont, FcUI_View_Vertex_Info_t* pInfo) {
    switch (pInfo->mType) {
    case FCUI_CONFIG_GRAPHICS_GL_0:
        return FcUI_Graph_Rectangle_Array_v2f_GL_0(pGraph, pFont, &pInfo->mData.mGLArray0);
    case FCUI_CONFIG_NONE:
    default:
        break;
    }
    return 0;
}

#endif //_FCUI_OBJECT_GRAPH_H_