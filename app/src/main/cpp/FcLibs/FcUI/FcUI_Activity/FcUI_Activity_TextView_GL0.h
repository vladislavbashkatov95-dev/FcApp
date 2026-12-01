#ifndef _FCUI_ACTIVITY_TEXTVIEW_GL0_H_
#define _FCUI_ACTIVITY_TEXTVIEW_GL0_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"

#include "FcUI/FcUI_Algo/FcUI_Poligon.h"

FCUIDEF FcError_t FcUI_Activity_TextView_mouse_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_Info_t* pView, FcUI_View_Field_t* pField, uint32_t keyCode, uint32_t x, uint32_t y){
    size_t i, j;
    ptrdiff_t mX, mY;
    FcUI_TextView_t* pTextView;
    FcUI_View_Vertex_Array_Info_GL0_t mArray;
    FcUI_Rect_t mRect;
    FcUI_Poligon_t mPoligon;
    FcError_t mError = FCUI_ERROR_NOERROR;
    if ((keyCode & FCWINDOW_MOUSE_Left_PRESS) &&
        (keyCode & FCWINDOW_MOUSE_Motion)){
        pTextView = &pView->mObject.mTextView;

        //mRect.mBottomLeft = FcVec2f(x - pTextView->mWidth / 2, y - pTextView->mHeight / 2);
        //mRect.mBottomRight = FcVec2f(x + pTextView->mWidth / 2, y - pTextView->mHeight / 2);
        //mRect.mTopLeft = FcVec2f(x - pTextView->mWidth / 2, y + pTextView->mHeight / 2);
        //mRect.mTopRight = FcVec2f(x + pTextView->mWidth / 2, y + pTextView->mHeight / 2);

        //mPoligon.mCount = 4;
        //mPoligon.mPoints[0] = FcVec2f(0, 0);
        //mPoligon.mPoints[1] = FcVec2f(pField->mWidth, 0);
        //mPoligon.mPoints[2] = FcVec2f(pField->mWidth, pField->mHeight);
        //mPoligon.mPoints[3] = FcVec2f(0, pField->mHeight);

        //if (collideRectPolygon(&mRect, &mPoligon))
        //    return mError;
        //pView->mBBOX_x0 = min(pField->mWidth, x - pTextView->mWidth / 2);
        //pView->mBBOX_x1 = min(pField->mWidth, x + pTextView->mWidth / 2);
        //pView->mBBOX_y0 = min(pField->mHeight, y - pTextView->mHeight / 2);
        //pView->mBBOX_y1 = min(pField->mHeight, y + pTextView->mHeight / 2);

        //FcUI_TextView_changePosition(pTextView, x, y);


        mArray.mVertex = (float(*)[6][3][4])FcUI_Buffer_Array_v3_GL_getData(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
        mArray.mOffsetVertex = pView->mOffsetVertex;;

        FcUI_TextView_Rectangle_Array_v2f_GL_0(&pView->mObject.mTextView, pActivity->mFont, &mArray);
        FcUI_Buffer_Array_v3_GL_sync(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0);
    }
    if (keyCode & FCWINDOW_MOUSE_ScrollUp){

    }
    if (keyCode & FCWINDOW_MOUSE_ScrollDown){

    }
    return mError;
}

FCUIDEF FcError_t FcUI_Activity_TextView_keyboard_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_Info_t* pView, uint32_t keyCode){

    size_t i, j;
    float (*mVertex)[6][3][4];
    FcUI_View_Vertex_Array_Info_GL0_t mArray;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pActivity), FCUI_ERROR_PARAMETERS);
    i = pView->mStart_ID;
    
    FcUI_TextView_appendSymbol(&pView->mObject.mTextView, keyCode);

    mArray.mVertex = (float(*)[6][3][4])FcUI_Buffer_Array_v3_GL_getData(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
    mArray.mOffsetVertex = pView->mOffsetVertex;
    j /= sizeof(float[6][3][4]);

    FcUI_TextView_Rectangle_Array_v2f_GL_0(&pView->mObject.mTextView, pActivity->mFont, &mArray);

    FcUI_Buffer_Array_v3_GL_sync(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0);

    gError:
    return mError;


}

FCUIDEF FcError_t FcUI_Activity_TextView_appendSymbol_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_Info_t* pView, uint32_t symbol){
    size_t i, j;
    float (*mVertex)[6][3][4];
    FcUI_View_Vertex_Array_Info_GL0_t mArray;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pActivity), FCUI_ERROR_PARAMETERS);
    i = pView->mStart_ID;
    
    FcUI_TextView_appendSymbol(&pView->mObject.mTextView, symbol);



    mArray.mVertex = (float(*)[6][3][4])FcUI_Buffer_Array_v3_GL_getData(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
    mArray.mOffsetVertex = pView->mOffsetVertex;
    j /= sizeof(float[6][3][4]);

    FcUI_TextView_Rectangle_Array_v2f_GL_0(&pView->mObject.mTextView, pActivity->mFont, &mArray);

    FcUI_Buffer_Array_v3_GL_sync(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0);

    gError:
    return mError;
}

#endif //_FCUI_ACTIVITY_TEXTVIEW_GL0_H_