#ifndef _FCUI_OBJECT_BUTTON_H_
#define _FCUI_OBJECT_BUTTON_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Config/FcUI_Config_Setting.h"
#include "FcUI/FcUI_Algo/FcUI_Rectangle.h"

enum {
    FCUI_BUTTON_DEFAULT,
    FCUI_BUTTON_PRESSED
};

typedef struct _FcUI_Object_Button_t {
	size_t				mID;
	size_t				mType;
	ptrdiff_t			mX;
	ptrdiff_t			mY;
	size_t				mWidth;
	size_t				mHeight;
	size_t				mFontHeight;
	uint32_t			mDefaultColor;
	uint32_t			mSelectColor;
	uint32_t			mTextColor;
	_TCHAR				mText[36];
	FCUICALLBACKPROC	mCallback;
	void*				mData;
}FcUI_Object_Button_t;


typedef struct _FcUI_Button_t {
	size_t				mID;
	size_t				mType;
    size_t              mStatus;
	ptrdiff_t			mX;
	ptrdiff_t			mY;
	size_t				mWidth;
	size_t				mHeight;
	size_t				mFontHeight;
	uint32_t			mDefaultColor;
	uint32_t			mSelectColor;
	uint32_t			mTextColor;
	_TCHAR				mText[36];
	FCUICALLBACKPROC	mCallback;
	void*				mData;
}FcUI_Button_t;



FCUIDEF FcError_t FcUI_Button(FcUI_Object_Button_t* pObject, FcUI_Button_t* pButton) {
	size_t i, mLength;
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pObject && pButton), FCUI_ERROR_PARAMETERS);
	pButton->mID			= pObject->mID;
	pButton->mType			= pObject->mType;
	pButton->mX				= pObject->mX;
	pButton->mY				= pObject->mY;
	pButton->mWidth			= pObject->mWidth;
	pButton->mHeight		= pObject->mHeight;
	pButton->mFontHeight	= pObject->mFontHeight ? pObject->mFontHeight : pObject->mHeight;
	pButton->mStatus		= FCUI_BUTTON_DEFAULT;
	pButton->mDefaultColor	= pObject->mDefaultColor;
	pButton->mSelectColor	= pObject->mSelectColor;
	pButton->mTextColor		= pObject->mTextColor;
	pButton->mCallback	= pObject->mCallback;
	pButton->mData		= pObject->mData;
	mLength = sizeof(pButton->mText) / sizeof(pButton->mText[0]);
	_tcsncpy(pButton->mText, pObject->mText, mLength - 1);
	pButton->mText[mLength - 1] = _T('\0');
gError:
	return mError;
}

FCUIDEF size_t FcUI_Button_Rectangle_Array_v2f_GL_0(FcUI_Button_t* pButton, FcUI_Font_t* pFont, FcUI_View_Vertex_Array_Info_GL0_t* pData) {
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
	ptrdiff_t startX;
	ptrdiff_t startY;
	ptrdiff_t mFontHeight;
	ptrdiff_t bboxX0;
	ptrdiff_t bboxX1;
	ptrdiff_t bboxY0;
	ptrdiff_t bboxY1;
	size_t imageWidth;
	size_t imageHeight;
	ptrdiff_t mTextWidth;
	FCUISAFECALL(mNumberRect, (pButton && pFont), 0);

	mText = pButton->mText;
	defaultColor = pButton->mDefaultColor;
	textColor = pButton->mTextColor;
	bg_color[0] = (uint8_t)(defaultColor & 0xFF);
	bg_color[1] = (uint8_t)((defaultColor >> 8) & 0xFF);
	bg_color[2] = (uint8_t)((defaultColor >> 16) & 0xFF);
	bg_color[3] = (uint8_t)((defaultColor >> 24) & 0xFF);
	fg_color[0] = (uint8_t)(textColor & 0xFF);
	fg_color[1] = (uint8_t)((textColor >> 8) & 0xFF);
	fg_color[2] = (uint8_t)((textColor >> 16) & 0xFF);
	fg_color[3] = 0;
	startX = pButton->mX - pButton->mWidth / 2;
	startY = pButton->mY - pButton->mHeight / 2;
	mFontHeight = pButton->mFontHeight;
	bboxX0 = startX;
	bboxX1 = startX + pButton->mWidth;
	bboxY0 = startY;
	bboxY1 = startY + pButton->mHeight;
	imageWidth = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mWidth : 0;
	imageHeight = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mHeight : 0;

	FCUISAFECALL(mNumberRect, (pData), mNumberRect + _tcslen(mText));

	mVertex = pData->mVertex;
	offsetVertex = pData->mOffsetVertex;

	mTextWidth = FcUI_Font_getTextWidth(pFont, mText, mFontHeight);

	curX = startX + (pButton->mWidth - mTextWidth) / 2;
	curY = startY + (pButton->mHeight - mFontHeight) / 2;

	_FcUI_RectangleGL_Array_vct_i_v4f(
		&mVertex[offsetVertex], 0, 0, 0, 0, 0, 0,
		startX, startY, pButton->mWidth, pButton->mHeight, bg_color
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

FCUIDEF size_t FcUI_Button_getNumberRectangle_Array(FcUI_Button_t* pButton, FcUI_Font_t* pFont, FcUI_Config_Setting_e config) {
	switch (config) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_Button_Rectangle_Array_v2f_GL_0(pButton, pFont, NULL);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}

FCUIDEF size_t FcUI_Button_setDataRectangle_Array(FcUI_Button_t* pButton, FcUI_Font_t* pFont, FcUI_View_Vertex_Info_t* pInfo) {
	switch (pInfo->mType) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_Button_Rectangle_Array_v2f_GL_0(pButton, pFont, &pInfo->mData.mGLArray0);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}

#endif //_FCUI_OBJECT_BUTTON_H_