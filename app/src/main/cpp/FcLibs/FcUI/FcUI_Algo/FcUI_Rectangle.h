#ifndef _FCUI_RECTANGLE_H_
#define _FCUI_RECTANGLE_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Font/FcUI_Font_Config.h"
#include "FcUI/FcUI_Config/FcUI_Config_Setting.h"

FCUIDEF FcError_t _FcUI_RectangleGL_v2f(
	float(*pBuffer)[16],
	int(*pIndex)[6],
	ptrdiff_t x, ptrdiff_t y,
	ptrdiff_t width, ptrdiff_t height)
{
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	if (!pBuffer ||
		!pIndex) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}
	(*pBuffer)[0 * 2 + 0] = (float)x - (float)width / 2;
	(*pBuffer)[0 * 2 + 1] = (float)y - (float)height / 2;
	(*pBuffer)[1 * 2 + 0] = 0;
	(*pBuffer)[1 * 2 + 1] = 0;

	(*pBuffer)[2 * 2 + 0] = (float)x - (float)width / 2 + (float)width;
	(*pBuffer)[2 * 2 + 1] = (float)y - (float)height / 2;
	(*pBuffer)[3 * 2 + 0] = 1;
	(*pBuffer)[3 * 2 + 1] = 0;

	(*pBuffer)[4 * 2 + 0] = (float)x - (float)width / 2 + (float)width;
	(*pBuffer)[4 * 2 + 1] = (float)y - (float)height / 2 + (float)height;
	(*pBuffer)[5 * 2 + 0] = 1;
	(*pBuffer)[5 * 2 + 1] = 1;

	(*pBuffer)[6 * 2 + 0] = (float)x - (float)width / 2;
	(*pBuffer)[6 * 2 + 1] = (float)y - (float)height / 2 + (float)height;
	(*pBuffer)[7 * 2 + 0] = 0;
	(*pBuffer)[7 * 2 + 1] = 1;

	(*pIndex)[0] = 0;
	(*pIndex)[1] = 1;
	(*pIndex)[2] = 3;
	(*pIndex)[3] = 3;
	(*pIndex)[4] = 2;
	(*pIndex)[5] = 1;
gError:
	return mError;
}

FCUIDEF size_t _FcUI_RectangleGL_Array_vct_i_v4f(
	float (*pBuffer)[6][3][4],
	float mSymbolStartX, float mSymbolStartY, float mSymbolWidth, float mSymbolHeight,
	float textureAtlasWidth, float textureAtlasHeight,
	ptrdiff_t startX, ptrdiff_t startY,
	ptrdiff_t width, ptrdiff_t height,
	const uint8_t mColor[4])
{
	size_t j;
	ptrdiff_t mWidthFlags[6], mHeightFlags[6];
	if (!pBuffer)
		goto gError;

	mWidthFlags[0] = 0; mHeightFlags[0] = 0;
	mWidthFlags[1] = 1; mHeightFlags[1] = 0;
	mWidthFlags[2] = 0; mHeightFlags[2] = 1;
	mWidthFlags[3] = 1; mHeightFlags[3] = 1;
	mWidthFlags[4] = 0; mHeightFlags[4] = 1;
	mWidthFlags[5] = 1; mHeightFlags[5] = 0;
	
	for (j = 0; j < 6; j++) {
		(*pBuffer)[j][0][0] = startX + width * mWidthFlags[j];
		(*pBuffer)[j][0][1] = startY + height * mHeightFlags[j];
		(*pBuffer)[j][0][2] = 0;
		(*pBuffer)[j][0][3] = 0;

		(*pBuffer)[j][1][0] = (float)mColor[0] / 255.;
		(*pBuffer)[j][1][1] = (float)mColor[1] / 255.;
		(*pBuffer)[j][1][2] = (float)mColor[2] / 255.;
		(*pBuffer)[j][1][3] = (float)mColor[3] / 255.;

		(*pBuffer)[j][2][0] = (mSymbolStartX + mSymbolWidth * mWidthFlags[j]) / textureAtlasWidth;
		(*pBuffer)[j][2][1] = (mSymbolStartY + mSymbolHeight * mHeightFlags[j]) / textureAtlasHeight;
		(*pBuffer)[j][2][2] = 0;
		(*pBuffer)[j][2][3] = 0;
	}

gError:
	return sizeof(*pBuffer) / sizeof(float);
}

FCUIDEF bool FcUI_Rectangle_setGlyph(
    float (*pVertex)[6][3][4],
    size_t* pOffsetVertex,
    FcUI_Font_t* pFont,
    size_t imageWidth, size_t imageHeight,
    ptrdiff_t bboxX0, ptrdiff_t bboxY0, ptrdiff_t bboxX1, ptrdiff_t bboxY1,
    ptrdiff_t* pCurX, ptrdiff_t* pCurY,
    size_t mFontHeight,
    const uint8_t color[4],
    _TCHAR ch
) {
    size_t glyphX, glyphY, glyphW, glyphH;

    const ptrdiff_t mFontWidth = FcFont_getAdvanceWidth(
        FcUI_Font_getFont(pFont), mFontHeight, ch, 0
    );

    if (ch == L'\n') {
        *pCurX = bboxX0;
        *pCurY -= mFontHeight;
        return true;
    }

    if (*pCurX + mFontWidth > bboxX1) {
        *pCurX = bboxX0;
        *pCurY -= mFontHeight;
    }

    if (*pCurY < bboxY0) 
        return false;
	if (*pCurY + mFontHeight > bboxY1)
		return false;
    if (*pCurX < bboxX0) 
        return false;
    

    if (FcUI_Font_Atlas_GlyphFind(pFont, ch, &glyphX, &glyphY, &glyphW, &glyphH)) {
        _FcUI_RectangleGL_Array_vct_i_v4f(
            &pVertex[*pOffsetVertex],
            glyphX, glyphY, glyphW, glyphH,
            imageWidth, imageHeight,
            *pCurX, *pCurY,
            mFontWidth, mFontHeight,
            color
        );
        (*pOffsetVertex)++;
    }

    *pCurX += mFontWidth;
    return true;
}

#endif //_FCUI_RECTANGLE_H_