#ifndef _FCUI_FONT_BASIC_H_
#define _FCUI_FONT_BASIC_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"

#include "FcUI_Font_Config.h"
#include "FcFont.h"
#include "FcUI/FcUI_Texture.h"
#include "FcUI/FcUI_Window.h"

typedef struct _FcUI_Font_Basic_t FcUI_Font_Basic_t;

FCUIDEF FcError_t FcUI_Font_Basic(FcFont_t* pFont, FcUI_Font_Basic_t* pFontBasic, const FcUI_Font_Basic_Config_t* pConfig, FcUI_Dictionary_1__TCHAR_t* pDictionary);
FCUIDEF FcFont_t*	 FcUI_Font_Basic_getFont(FcUI_Font_Basic_t* pFont);
/*FCUIDEF	FcUI_Error_t FcUI_Font_Basic_drawAtlas(FcUI_Font_Basic_t* pFont, FcUI_Texture_2D_t* pTexture);
FCUIDEF FcUI_Error_t FcUI_Font_Basic_drawAtlas_queue(FcWindow_t* pWindow, FcUI_Font_Basic_t* pFont, FcUI_Texture_2D_t* pTexture);*/
FCUIDEF FcError_t FcUI_Font_Basic_free(FcUI_Font_Basic_t* pFont);

FCUIDEF FcError_t FcUI_Font_Basic(FcFont_t* pFont, FcUI_Font_Basic_t* pFontBasic, const FcUI_Font_Basic_Config_t* pConfig, FcUI_Dictionary_1__TCHAR_t* pDictionary) {
	FcFont_Metrics_t				mMetrics;
	FcError_t						mError;
	FcFont_Atlas_Config_t			mAtlasConfig;
	size_t							i, mWidth, mHeight;
	mError = FCUI_ERROR_NOERROR;
	memset(&mAtlasConfig, 0, sizeof(mAtlasConfig));
	FCUISAFECALL(mError, (pFontBasic && pConfig), FCUI_ERROR_PARAMETERS);
	mWidth = 0, mHeight = 0;

	for (i = 0; i < pDictionary->mLength; ++i) {
		FCUISAFECALLF(mError, FcFont_getMetrics(pFont, &mMetrics, 0, 0, pConfig->mPixelHeight, pDictionary->mText[i][0]));
		mWidth += mMetrics.mAdvanceWidth;
	}
	mHeight = sqrt(mWidth * pConfig->mPixelHeight);
	mWidth = sqrt(mWidth * pConfig->mPixelHeight);

	mWidth = (mWidth > 0) ? FcMath_CeilPow2(mWidth) : 64;
	mHeight = (mHeight > 0) ? FcMath_CeilPow2(mHeight) : 64;
	
	for (i = 0; pDictionary->mText[i][0]; i++);
	
	FCUISAFECALLF(mError, FcFont_Atlas_getFontAtlas(&pFontBasic->mAtlas, pFont, pConfig->mPixelHeight, 4, &pDictionary->mText[0][0], i));



gError:
	return mError;
}

/*FCUIDEF	FcUI_Error_t FcUI_Font_Basic_drawAtlas(FcUI_Font_Basic_t* pFont, FcUI_Texture_2D_t* pTexture) {
	FcUI_Error_t mError;
	size_t x, y, i, mWidth, mHeight;
	FCUISAFECALL(mError, (pFont && pTexture), FCUI_ERROR_PARAMETERS);
	mWidth = FcUI_Texture_getWidth(pTexture);
	mHeight = FcUI_Texture_getHeight(pTexture);
	mWidth = min(pFont->mAtlas.mImage->mWidth, mWidth);
	mHeight = min(pFont->mAtlas.mImage->mHeight, mHeight);
	for (y = 0; y < mHeight; y++) {
		for (x = 0; x < mWidth; x++) {
			FcUI_Texture_set(pTexture, y, x, pFont->mAtlas.mImage->mData[y * mWidth + x]);
		}
	}
	FCUISAFECALLF(mError, FcUI_Texture_update(pTexture));
gError:
	return mError;
}

FCUIDEF FcUI_Error_t FcUI_Font_Basic_drawAtlas_queue(FcWindow_t* pWindow, FcUI_Font_Basic_t* pFont, FcUI_Texture_2D_t* pTexture) {
	FcUI_Error_t mError;
	size_t x, y, i, mWidth, mHeight;
	FCUISAFECALL(mError, (pFont && pTexture), FCUI_ERROR_PARAMETERS);
	mWidth = FcUI_Texture_getWidth(pTexture);
	mHeight = FcUI_Texture_getHeight(pTexture);
	mWidth = min(pFont->mAtlas.mImage->mWidth, mWidth);
	mHeight = min(pFont->mAtlas.mImage->mHeight, mHeight);
	for (y = 0; y < mHeight; y++) {
		for (x = 0; x < mWidth; x++) {
			FcUI_Texture_set(pTexture, y, x, pFont->mAtlas.mImage->mData[y * mWidth + x]);
		}
	}
	FCUISAFECALLF(mError, FcUI_Texture_update_queue(pWindow, pTexture));
gError:
	return mError;
}*/

FCUIDEF FcError_t FcUI_Font_Basic_free(FcUI_Font_Basic_t* pFont) {
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	if (!pFont) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}
	FcFont_Atlas_Free(&pFont->mAtlas);
gError:
	return mError;
}

#endif //_FCUI_FONT_BASIC_H_