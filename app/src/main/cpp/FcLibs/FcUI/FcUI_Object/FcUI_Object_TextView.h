#ifndef _FCUI_OBJECT_TEXTVIEW_H_
#define _FCUI_OBJECT_TEXTVIEW_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Config/FcUI_Config_Setting.h"
#include "FcUI/FcUI_Algo/FcUI_Rectangle.h"

enum {
	FCUI_ACTIVITY_TEXTVIEW_DEFAULT,
	FCUI_ACTIVITY_TEXTVIEW_INPUT_ADD,
	FCUI_ACTIVITY_TEXTVIEW_INPUT_DEL,
	FCUI_ACTIVITY_TEXTVIEW_INPUT_MOVE,
	FCUI_ACTIVITY_TEXTVIEW_INPUT_CLOSE
};

typedef size_t FcUI_Activity_TextView_GL0_t;

typedef struct _FcUI_Object_TextView_t {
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
	_TCHAR				mText[256];
	FCUICALLBACKPROC	mCallback;
	void* mData;
}FcUI_Object_TextView_t;

typedef struct _FcUI_TextView_t {
	size_t										mID;
	FcUI_Activity_TextView_GL0_t				mStatus;
	ptrdiff_t									mX;
	ptrdiff_t									mY;
	size_t										mWidth;
	size_t										mHeight;
	size_t										mFontHeight;
	uint32_t									mDefaultColor;
	uint32_t									mSelectColor;
	uint32_t									mTextColor;
	int32_t									    mTextCursorX;
	int32_t									    mTextCursorY;
	uint32_t									mTextOffset;

	uint32_t									mMaxTextOffset;
	uint32_t									mCurrTextOffset;

	_TCHAR										mText[256];
	FCUICALLBACKPROC							mCallback;
	size_t 										mOffsetVertexStart;
	size_t 										mOffsetVertexEnd;
	void* mData;
}FcUI_TextView_t;

FCUIDEF FcError_t FcUI_TextView(FcUI_Object_TextView_t* pObject, FcUI_TextView_t* pTextView);
FCUIDEF FcError_t FcUI_TextView_changePosition(FcUI_TextView_t* pTextView, size_t x, size_t y);
FCUIDEF FcError_t FcUI_TextView_appendSymbol(FcUI_TextView_t* pTextView, TCHAR symbol);
FCUIDEF FcError_t FcUI_TextView_setText(FcUI_TextView_t* pTextView, TCHAR* pText);
FCUIDEF FcError_t FcUI_TextView_deleteSymbol(FcUI_TextView_t* pTextView);

FCUIDEF FcError_t FcUI_TextView(FcUI_Object_TextView_t* pObject, FcUI_TextView_t* pTextView) {
	size_t i;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pObject && pTextView), FCUI_ERROR_PARAMETERS);
	pTextView->mID = pObject->mID;
	pTextView->mStatus = FCUI_ACTIVITY_TEXTVIEW_DEFAULT;
	pTextView->mX = pObject->mX;
	pTextView->mY = pObject->mY;
	pTextView->mWidth = pObject->mWidth;
	pTextView->mHeight = pObject->mHeight;
	pTextView->mFontHeight = min(pObject->mWidth, min(pObject->mFontHeight, pObject->mHeight));
	pTextView->mDefaultColor = pObject->mDefaultColor;
	pTextView->mSelectColor = pObject->mSelectColor;
	pTextView->mTextColor = pObject->mTextColor;
	pTextView->mCallback = pObject->mCallback;
	pTextView->mData = pObject->mData;
	pTextView->mTextOffset = 0;
	pTextView->mTextCursorX = pObject->mX - pObject->mWidth / 2;
	pTextView->mTextCursorY = pObject->mY + pObject->mHeight / 2 - pTextView->mFontHeight;
	for (i = 0; i < 256 && pObject->mText[i]; i++)
		pTextView->mText[i] = pObject->mText[i];

	pTextView->mMaxTextOffset = i;
	pTextView->mCurrTextOffset = i;

	pTextView->mText[i] = 0;
	pTextView->mTextOffset = i;
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_TextView_changePosition(FcUI_TextView_t* pTextView, size_t x, size_t y) {
	size_t j;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pTextView), FCUI_ERROR_PARAMETERS);

	pTextView->mX = x;
	pTextView->mY = y;
	pTextView->mTextCursorX = pTextView->mX - pTextView->mWidth / 2;
	pTextView->mTextCursorY = pTextView->mY + pTextView->mHeight / 2 - pTextView->mFontHeight;

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_TextView_appendSymbol(FcUI_TextView_t* pTextView, TCHAR symbol) {
	size_t j;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pTextView), FCUI_ERROR_PARAMETERS);

	j = pTextView->mTextOffset;
	pTextView->mText[j] = symbol;
	pTextView->mTextOffset = min(255, j + 1);
	pTextView->mText[pTextView->mTextOffset] = 0;

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_TextView_deleteSymbol(FcUI_TextView_t* pTextView) {
	ptrdiff_t j;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pTextView), FCUI_ERROR_PARAMETERS);

	j = pTextView->mTextOffset;
	pTextView->mText[j] = 0;
	pTextView->mTextOffset = max(0, j - 1);

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_TextView_setText(FcUI_TextView_t* pTextView, const _TCHAR* pText) {
	size_t i;
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pTextView && pText), FCUI_ERROR_PARAMETERS);

	for (i = 0; i <= 255 && pText[i] && i < pTextView->mMaxTextOffset; i++) {
		pTextView->mText[i] = pText[i];
	}
	//pTextView->mMaxTextOffset = i;
	for (; i < pTextView->mMaxTextOffset; i++) {
		pTextView->mText[i] = ' ';
	}

	pTextView->mCurrTextOffset = min(255, pTextView->mMaxTextOffset);

gError:
	return mError;
}

FCUIDEF size_t FcUI_TextView_Rectangle_Array_appendSymbol_v2f_GL_0(FcUI_TextView_t* pTextView, FcUI_Font_t* pFont, FcUI_View_Vertex_Array_Info_GL0_t* pData) {
	return 0;
}

FCUIDEF size_t FcUI_TextView_Rectangle_Array_v2f_GL_0(FcUI_TextView_t* pTextView, FcUI_Font_t* pFont, FcUI_View_Vertex_Array_Info_GL0_t* pData) {
	size_t i, mNumberRect  = 1;

	_TCHAR* mText;
	uint32_t textColor;
	uint32_t defaultColor;

	uint8_t bg_color[4];
	uint8_t fg_color[4];

	ptrdiff_t startX;
	ptrdiff_t startY;
	ptrdiff_t fontHeight;
	ptrdiff_t bboxX0;
	ptrdiff_t bboxX1;
	ptrdiff_t bboxY0;
	ptrdiff_t bboxY1;
	size_t imageWidth;
	size_t imageHeight;

	float (*mVertex)[6][3][4];
	size_t offsetVertex;
	ptrdiff_t curX;
	ptrdiff_t curY;

	FCUISAFECALL(mNumberRect, (pTextView && pFont), 0);
	FCUISAFECALL(mNumberRect, (pData), (mNumberRect + _tcslen(pTextView->mText)));

	mText = pTextView->mText;
	textColor = pTextView->mTextColor;
	defaultColor = pTextView->mDefaultColor;

	bg_color[0] = (uint8_t)((defaultColor >> 0) & 0xFF);
	bg_color[1] = (uint8_t)((defaultColor >> 8) & 0xFF);
	bg_color[2] = (uint8_t)((defaultColor >> 16) & 0xFF);
	bg_color[3] = (uint8_t)((defaultColor >> 24) & 0xFF);

	fg_color[0] =   (uint8_t)((textColor >> 0) & 0xFF);
	fg_color[1] = 	(uint8_t)((textColor >> 8) & 0xFF);
	fg_color[2] = 	(uint8_t)((textColor >> 16) & 0xFF);
	fg_color[3] = 	0;

	startX = pTextView->mX - pTextView->mWidth / 2;
	startY = pTextView->mY - pTextView->mHeight / 2;
	fontHeight = (ptrdiff_t)pTextView->mFontHeight;
	bboxX0 = startX;
	bboxX1 = startX + pTextView->mWidth;
	bboxY0 = startY;
	bboxY1 = startY + pTextView->mHeight;
	imageWidth = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mWidth : 0;
	imageHeight = FcUI_Font_getAtlas_Image(pFont) ? FcUI_Font_getAtlas_Image(pFont)->mHeight : 0;

	mVertex = pData->mVertex;
	offsetVertex = pData->mOffsetVertex;

	_FcUI_RectangleGL_Array_vct_i_v4f(&mVertex[offsetVertex++], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
	                                  startX, startY, pTextView->mWidth, pTextView->mHeight, bg_color);

	curX = pTextView->mTextCursorX;
	curY = pTextView->mTextCursorY;

	for (i = 0; mText[i]; i++) {
		if (!FcUI_Rectangle_setGlyph(
			mVertex, &offsetVertex,
			pFont, imageWidth, imageHeight,
			bboxX0, bboxY0, bboxX1, bboxY1,
			&curX, &curY, fontHeight, fg_color, mText[i]
		)) {
			break;
		}
	}

	for (; i < pTextView->mMaxTextOffset; i++) {
		if (!FcUI_Rectangle_setGlyph(
			mVertex, &offsetVertex,
			pFont, imageWidth, imageHeight,
			bboxX0, bboxY0, bboxX1, bboxY1,
			&curX, &curY, fontHeight, fg_color, ' '
		)) {
			break;
		}
	}

	pData->mOffsetVertex = offsetVertex;
gError:
	return mNumberRect;
}

FCUIDEF size_t FcUI_TextView_getNumberRectangle_Array(FcUI_TextView_t* pTextView, FcUI_Font_t* pFont, FcUI_Config_Setting_e config) {
	switch (config) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_TextView_Rectangle_Array_v2f_GL_0(pTextView, pFont, NULL);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}

FCUIDEF size_t FcUI_TextView_setDataRectangle_Array(FcUI_TextView_t* pTextView, FcUI_Font_t* pFont, FcUI_View_Vertex_Info_t* pInfo) {
	switch (pInfo->mType) {
	case FCUI_CONFIG_GRAPHICS_GL_0:
		return FcUI_TextView_Rectangle_Array_v2f_GL_0(pTextView, pFont, &pInfo->mData.mGLArray0);
	case FCUI_CONFIG_NONE:
	default:
		break;
	}
	return 0;
}

#endif //_FCUI_OBJECT_TEXTVIEW_H_