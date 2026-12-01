#ifndef _FCUI_ACTIVITY_SLIDER_GL0_H_
#define _FCUI_ACTIVITY_SLIDER_GL0_H_


#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Setting.h"

#include "FcUI/FcUI_Algo/FcUI_Poligon.h"


FCUIDEF FcError_t FcUI_Activity_Slider_mouse_GL0(FcUI_Activity_GL0_t *pActivity, FcUI_View_Info_t *pView,
                                                         FcUI_View_Field_t *pField, uint32_t keyCode, uint32_t x,
                                                         uint32_t y) {
    size_t j;
    FcUI_Slider_t *pSlider;
    FcUI_View_Vertex_Array_Info_GL0_t mArray;
    FcError_t mError = FCUI_ERROR_NOERROR;
    if (keyCode & FCWINDOW_MOUSE_Left_PRESS) {
        pSlider = &pView->mObject.mSlider;


        mArray.mVertex = (float(*)[6][3][4]) FcUI_Buffer_Array_v3_GL_getData(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0, &j);
        mArray.mOffsetVertex = pView->mOffsetVertex;
        pView->mObject.mSlider.mCurrentValue = (x - (pView->mObject.mSlider.mX - pView->mObject.mSlider.mWidth / 2)) / pView->mObject.mSlider.mStepValue;
        FcUI_Slider_Rectangle_Array_v2f_GL_0(&pView->mObject.mSlider, pActivity->mFont, &mArray);
        FcUI_Buffer_Array_v3_GL_sync(&pActivity->mTypeConfig->mData.mGraphics_0.mBuffer0);
    }
    if (keyCode & FCWINDOW_MOUSE_ScrollUp) {
    }
    if (keyCode & FCWINDOW_MOUSE_ScrollDown) {
    }
    return mError;
}

#endif //_FCUI_ACTIVITY_SLIDER_GL0_H_
