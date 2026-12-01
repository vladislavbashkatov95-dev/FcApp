#ifndef _FcUI_Activity_RadioButton_GL0_H_
#define _FcUI_Activity_RadioButton_GL0_H_


#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"

#include "FcUI/FcUI_Algo/FcUI_Poligon.h"


FCUIDEF FcError_t FcUI_Activity_RadioButton_mouse_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_Info_t* pView, FcUI_View_Field_t* pField, uint32_t keyCode, uint32_t x, uint32_t y) {
    size_t i, j;
    ptrdiff_t mX, mY;
    FcUI_RadioButton_t* pRadioButton;
    FcUI_View_Vertex_Array_Info_GL0_t mArray;
    FcUI_Rect_t mRect;
    FcUI_Poligon_t mPoligon;
    FcError_t mError = FCUI_ERROR_NOERROR;
    if (keyCode & FCWINDOW_MOUSE_Left_PRESS ||
        keyCode & FCWINDOW_MOUSE_Left_Double_PRESS ||
        keyCode & FCWINDOW_TOUCH_TAP_PRESS) {
        pRadioButton = &pView->mObject.mRadioButton;

        pView->mBBOX_x0 = min(pField->mWidth, x - pRadioButton->mWidth / 2);
        pView->mBBOX_x1 = min(pField->mWidth, x + pRadioButton->mWidth / 2);
        pView->mBBOX_y0 = min(pField->mHeight, y - pRadioButton->mHeight / 2);
        pView->mBBOX_y1 = min(pField->mHeight, y + pRadioButton->mHeight / 2);

        pRadioButton->mButtonSelect = pRadioButton->mButtonSelect == 1 ? 2 : 1;

        mArray.mVertex = (float(*)[6][3][4])FcUI_Buffer_Array_v3_GL_getData(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
        mArray.mOffsetVertex = pView->mOffsetVertex;;

        FcUI_RadioButton_Rectangle_Array_v2f_GL_0(&pView->mObject.mRadioButton, pActivity->mFont, &mArray);
        FcUI_Buffer_Array_v3_GL_sync(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0);
    }
    if (keyCode & FCWINDOW_MOUSE_ScrollUp) {

    }
    if (keyCode & FCWINDOW_MOUSE_ScrollDown) {

    }
    return mError;
}

#endif //_FcUI_Activity_RadioButton_GL0_H_