#ifndef _FCUI_OBJECT_RADIOBUTTON_H_
#define _FCUI_OBJECT_RADIOBUTTON_H_


#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Config/FcUI_Config_Setting.h"
#include "FcUI/FcUI_Algo/FcUI_Rectangle.h"

enum {
	FCUI_ACTIVITY_RADIOBUTTON_DISABLE,
	FCUI_ACTIVITY_RADIOBUTTON_ENABLE
};

typedef size_t FcUI_Activity_RadioButton_GL0_t;

typedef struct _FcUI_Object_RadioButton_t {
	size_t				mID;
	size_t				mType;
	ptrdiff_t			mX;
	ptrdiff_t			mY;
	size_t				mHeight;
	size_t				mWidth;
	size_t				mFontHeight;
	uint32_t			mDefaultColor;
	uint32_t			mSelectColor;
	uint32_t			mFontColor;
	_TCHAR				mText[256];
	FCUICALLBACKPROC	mCallback;
	void*				mData;
	FcUI_Activity_RadioButton_GL0_t				mStatus;
}FcUI_Object_RadioButton_t;


typedef struct _FcUI_RadioButton_t {
	size_t										mID;
	FcUI_Activity_RadioButton_GL0_t				mStatus;
	ptrdiff_t									mX;
	ptrdiff_t									mY;
	size_t										mWidth;
	size_t										mHeight;
	size_t										mButtonSelect;
	size_t										mFontHeight;
	uint32_t									mDefaultColor;
	uint32_t									mSelectColor;
	uint32_t									mFontColor;
	FCUICALLBACKPROC							mCallback;
	size_t 										mOffsetVertexStart;
	size_t 										mOffsetVertexEnd;
	_TCHAR										mText[256];
	void*										mData;

}FcUI_RadioButton_t;



FCUIDEF FcError_t FcUI_RadioButton(FcUI_Object_RadioButton_t* pObject, FcUI_RadioButton_t* mRadioButton) {
	size_t i, mLength;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pObject && mRadioButton), FCUI_ERROR_PARAMETERS);
	mRadioButton->mID = pObject->mID;
	//mRadioButton->mStatus = FCUI_ACTIVITY_RADIOBUTTON_DISABLE;
	mRadioButton->mX = pObject->mX;
	mRadioButton->mY = pObject->mY;
	mRadioButton->mWidth = pObject->mWidth;
	mRadioButton->mHeight = pObject->mHeight;
	mRadioButton->mFontHeight = pObject->mFontHeight;
	mRadioButton->mDefaultColor = pObject->mDefaultColor;
	mRadioButton->mSelectColor = pObject->mSelectColor;
	mRadioButton->mCallback = pObject->mCallback;
	mRadioButton->mData = pObject->mData;
	mRadioButton->mButtonSelect = pObject->mStatus == FCUI_ACTIVITY_RADIOBUTTON_ENABLE ? 2 :  1;
	mRadioButton->mStatus = pObject->mStatus;
	mRadioButton->mFontColor = pObject->mFontColor;
	mLength = min(sizeof(pObject->mText) / sizeof(*pObject->mText), sizeof(mRadioButton->mText) / sizeof(*pObject->mText)) - 1;
	for (i = 0; i < mLength; i++)
		mRadioButton->mText[i] = pObject->mText[i];
	gError:
	return mError;
}

FCUIDEF size_t FcUI_RadioButton_Rectangle_Array_v2f_GL_0(FcUI_RadioButton_t* pRadioButton, FcUI_Font_t* pFont, FcUI_View_Vertex_Array_Info_GL0_t* pData) {
	size_t i, mNumberRect = 3; 
	_TCHAR* text;
	uint32_t defaultColor;
	uint32_t selectColor;
	uint32_t fontColor;
	uint8_t bgSelected[4];
	uint8_t bgNormal[4];
	uint8_t bgDefault[4];
	uint8_t fgColor[4];
	ptrdiff_t startX;
	ptrdiff_t startY;
	ptrdiff_t btnWidth;
	ptrdiff_t btnHeight;

	ptrdiff_t checkPadding;
	ptrdiff_t checkSize;
	ptrdiff_t checkX;
	ptrdiff_t checkY;

	ptrdiff_t textStartX;
	ptrdiff_t textStartY;
	ptrdiff_t textWidth;
	ptrdiff_t textHeight;

	size_t imageWidth;
	size_t imageHeight;

	float (*mVertex)[6][3][4];
	size_t offsetVertex;
	ptrdiff_t fontHeight;
	ptrdiff_t bboxX0;
	ptrdiff_t bboxY0;
	ptrdiff_t bboxX1;
	ptrdiff_t bboxY1;

	ptrdiff_t curX;
	ptrdiff_t curY;


	FCUISAFECALL(mNumberRect, (pRadioButton && pFont), 0);
	FCUISAFECALL(mNumberRect, (pData), (mNumberRect + _tcslen(pRadioButton->mText)));

    text = pRadioButton->mText;
    defaultColor = pRadioButton->mDefaultColor;
    selectColor = pRadioButton->mSelectColor;
    fontColor = pRadioButton->mFontColor;

	bgSelected[0] = 0;
	bgSelected[1] = 0;
	bgSelected[2] = 0;
	bgSelected[3] = 0;
	bgNormal[0] = 255;
	bgNormal[1] = 255;
	bgNormal[2] = 255;
	bgNormal[3] = 15;
	bgDefault[0] = (uint8_t)((defaultColor >> 0) & 0xFF);
	bgDefault[1] = (uint8_t)((defaultColor >> 8) & 0xFF);
	bgDefault[2] = (uint8_t)((defaultColor >> 16) & 0xFF);
	bgDefault[3] = 255;
	fgColor[0] = (uint8_t)((fontColor >> 0) & 0xFF);
	fgColor[1] = (uint8_t)((fontColor >> 8) & 0xFF);
	fgColor[2] = (uint8_t)((fontColor >> 16) & 0xFF);
	fgColor[3] = 0;

	if (pRadioButton->mButtonSelect == 2) {
		bgSelected[0] = (uint8_t)(selectColor & 0xFF);
		bgSelected[1] = (uint8_t)((selectColor >> 8) & 0xFF);
		bgSelected[2] = (uint8_t)((selectColor >> 16) & 0xFF);
		bgSelected[3] = 255;
	}

	startX = pRadioButton->mX - pRadioButton->mWidth / 2;
	startY = pRadioButton->mY - pRadioButton->mHeight / 2;

	btnWidth = pRadioButton->mHeight;
	btnHeight = pRadioButton->mHeight;

	checkPadding = btnWidth / 6;
	checkSize = btnWidth - checkPadding * 2;
	checkX = startX + checkPadding;
	checkY = startY + checkPadding;

	textStartX = startX + btnWidth;
	textStartY = startY + (btnHeight - pRadioButton->mFontHeight);
	textWidth = pRadioButton->mWidth - btnWidth;
	textHeight = pRadioButton->mHeight;

	imageWidth = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mWidth : 0;
	imageHeight = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mHeight : 0;

	mVertex= pData->mVertex;
	offsetVertex = pData->mOffsetVertex;

	_FcUI_RectangleGL_Array_vct_i_v4f(&mVertex[offsetVertex++], 0,0,0,0,0,0,
	                                  startX, startY, pRadioButton->mWidth, pRadioButton->mHeight, bgNormal);

	_FcUI_RectangleGL_Array_vct_i_v4f(&mVertex[offsetVertex++], 0,0,0,0,0,0,
	                                  startX, startY, btnWidth, btnHeight, bgDefault);

	//if (pRadioButton->mButtonSelect == 2) {
		_FcUI_RectangleGL_Array_vct_i_v4f(&mVertex[offsetVertex++], 0,0,0,0,0,0,
		                                  checkX, checkY, checkSize, checkSize, bgSelected);
	//}

	fontHeight = pRadioButton->mFontHeight;
	bboxX0 = textStartX;
	bboxY0 = startY;
	bboxX1 = textStartX + textWidth;
	bboxY1 = startY + btnHeight;

	curX = textStartX;
	curY = textStartY;

	for (i = 0; text[i]; i++, mNumberRect++) {

		if (!FcUI_Rectangle_setGlyph(
			mVertex, &offsetVertex,
			pFont, imageWidth, imageHeight,
			bboxX0, bboxY0, bboxX1, bboxY1,
			&curX, &curY, fontHeight, fgColor, text[i]
		)) {
			break;
		}
	}

	pData->mOffsetVertex = offsetVertex;
gError:
	return mNumberRect; 
}

FCUIDEF size_t FcUI_RadioButton_getNumberRectangle_Array(FcUI_RadioButton_t* pRadioButton, FcUI_Font_t* pFont, FcUI_Config_Setting_e config) {
	switch (config) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_RadioButton_Rectangle_Array_v2f_GL_0(pRadioButton, pFont, NULL);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}

FCUIDEF size_t FcUI_RadioButton_setDataRectangle_Array(FcUI_RadioButton_t* pRadioButton, FcUI_Font_t* pFont, FcUI_View_Vertex_Info_t* pInfo) {
	switch (pInfo->mType) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_RadioButton_Rectangle_Array_v2f_GL_0(pRadioButton, pFont, &pInfo->mData.mGLArray0);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}
#endif //_FCUI_OBJECT_RADIOBUTTON_H_