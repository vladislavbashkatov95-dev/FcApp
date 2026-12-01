#ifndef _FCUI_FONT_CONFIG_H_
#define _FCUI_FONT_CONFIG_H_

#include "FcUI/FcUI_Algo/FcUI_Dictionary.h"

typedef enum _FcUI_Font_Type_e {
    FCUI_FONT_NONE = 0,
    FCUI_FONT_ATLAS,
	FCUI_FONT_ATLAS_SDF,
    FCUI_FONT_ATLAS_MSDF,
    FCUI_FONT_CURVE2
}FcUI_Font_Type_e;

typedef struct _FcUI_Font_Basic_Config_t {
	size_t						mPixelHeight;
}FcUI_Font_Basic_Config_t;

typedef struct _FcUI_Font_Curve2_Config_t {
    size_t i;
}FcUI_Font_Curve2_Config_t;

typedef union _FcUI_Font_Config_Type_u{
    FcUI_Font_Basic_Config_t	mBasic;
	FcUI_Font_Curve2_Config_t	mCurve2;
}FcUI_Font_Config_Type_u;

typedef struct _FcUI_Font_Config_t{
    FcUI_Font_Type_e           mType;
	_TCHAR					   mFontName[256];
    _TCHAR                     mDictionary[256];
    FcUI_Font_Config_Type_u    mData;
}FcUI_Font_Config_t;

typedef struct _FcUI_Font_Basic_SDF_t {
	FcFont_Atlas_t*		            mSDF;
}FcUI_Font_Basic_SDF_t;

typedef struct _FcUI_Font_Basic_MSDF_t {
    FcFont_Atlas_t*		            mMSDF;
}FcUI_Font_Basic_MSDF_t;

typedef struct _FcUI_Font_Basic_t {
    FcFont_Atlas_t*	                mAtlas;
}FcUI_Font_Basic_t;

typedef struct _FcUI_Font_Curve2_t {
    size_t i;
}FcUI_Font_Curve2_t;

typedef union _FcUI_Font_Type_u {
    FcUI_Font_Basic_MSDF_t      mBasicMSDF;
	FcUI_Font_Basic_SDF_t       mBasicSDF;
    FcUI_Font_Basic_t           mBasic;
    FcUI_Font_Curve2_t          mCurve2;
}FcUI_Font_Type_u;

typedef struct _FcUI_Font_t {
    FcUI_Font_Type_e mType;
	FcFont_t		 mFont;
    FcUI_Font_Type_u mFontType;
}FcUI_Font_t;

FCUIDEF bool FcUI_Font_Atlas_GlyphFind(FcUI_Font_t* pFont, _TCHAR symbol, size_t* mSymbolStartX, size_t* mSymbolStartY, size_t* mWidth, size_t* mHeight) {
    size_t j, mNumberGlyph;
    FcFont_Atlas_Glyph_t* mGlyphs;
    mNumberGlyph = pFont->mType == FCUI_FONT_ATLAS_SDF ? pFont->mFontType.mBasicSDF.mSDF->mGlyphCount : 0;
    mNumberGlyph = pFont->mType == FCUI_FONT_ATLAS ? pFont->mFontType.mBasic.mAtlas->mGlyphCount : mNumberGlyph;
    mGlyphs = pFont->mFontType.mBasic.mAtlas->mGlyphs;
    for (j = 0; j < mNumberGlyph; j++) {
        if (symbol == mGlyphs[j].mUnicode) {
            switch (pFont->mType) {
            case FCUI_FONT_NONE:
                break;
            case FCUI_FONT_ATLAS_MSDF:
            case FCUI_FONT_ATLAS_SDF:
            case FCUI_FONT_ATLAS:
            case FCUI_FONT_CURVE2:
                *mSymbolStartX  = mGlyphs[j].mOffsetX;
                *mSymbolStartY  = mGlyphs[j].mOffsetY;
                *mWidth         = mGlyphs[j].mWidth;
                *mHeight        = mGlyphs[j].mHeight;
                return true;
            }
        }
    }
    return false;
}

FCUIDEF size_t FcUI_Font_getTextWidth(FcUI_Font_t* pFont, const _TCHAR* pSymbol, size_t fontHeight) {
    size_t mLength;
    mLength = 0;
    while (*pSymbol) {
        mLength += FcFont_getAdvanceWidth(&pFont->mFont, fontHeight, *pSymbol, 0);
        pSymbol++;
    }
    return mLength;
}

FCUIDEF FcUI_Font_Type_e       FcUI_Font_getType(FcUI_Font_t* pFont) {
    return pFont ? pFont->mType : FCUI_FONT_NONE;
}

FCUIDEF FcFont_t* FcUI_Font_getFont(FcUI_Font_t* pFont) {
    FcFont_t* mFont = NULL;
    if (pFont) {
        if (pFont->mType == FCUI_FONT_ATLAS)
            mFont = &pFont->mFont;
		else if (pFont->mType == FCUI_FONT_ATLAS_SDF)
			mFont = &pFont->mFont;
        else if (pFont->mType == FCUI_FONT_CURVE2)
            mFont = &pFont->mFont;
    }
    return mFont;
}

FCUIDEF FcImage_FcFont_RGBA_t*       FcUI_Font_getAtlas_Image(FcUI_Font_t* pFont) {
    if (pFont) {
		if (pFont->mType == FCUI_FONT_ATLAS)
			return FcFont_Atlas_getImage(pFont->mFontType.mBasic.mAtlas);
		if (pFont->mType == FCUI_FONT_ATLAS_SDF)
			return FcFont_Atlas_getImage(pFont->mFontType.mBasicSDF.mSDF);
    }
    return NULL;
}

#endif //_FCUI_FONT_CONFIG_H_