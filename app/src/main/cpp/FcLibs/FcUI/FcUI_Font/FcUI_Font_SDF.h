#ifndef _FCUI_FONT_BASIC_SDF_H_
#define _FCUI_FONT_BASIC_SDF_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI_Font_Config.h"

typedef struct _FcUI_Font_Basic_SDF_t FcUI_Font_Basic_SDF_t;
typedef struct _FcUI_Font_Basic_MSDF_t FcUI_Font_Basic_MSDF_t;

FCUIDEF FcError_t FcUI_Font_Basic_SDF(FcFont_t* pFont, FcUI_Font_Basic_SDF_t* pFontSDF, const FcUI_Font_Basic_Config_t* pConfig, FcUI_Dictionary_1__TCHAR_t* pDictionary) {

	FcError_t						mError;
	size_t							i;

	mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pFont && pFontSDF && pConfig && pDictionary), FCUI_ERROR_PARAMETERS);

	for (i = 0; pDictionary->mText[i][0]; i++);

	FCFONTSAFECALLF(mError, FcFont_Atlas_getFontAtlas(&pFontSDF->mSDF, pFont, pConfig->mPixelHeight, 4, &pDictionary->mText[0][0], i));

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Font_Basic_SDF_free(FcUI_Font_Basic_SDF_t* pFont) {
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pFont), FCUI_ERROR_PARAMETERS);
	FcFont_Atlas_Free(&pFont->mSDF);

gError:
	return mError;
}


FCUIDEF FcError_t FcUI_Font_Basic_MSDF(FcFont_t* pFont, FcUI_Font_Basic_MSDF_t* pFontMSDF, const FcUI_Font_Basic_Config_t* pConfig, FcUI_Dictionary_1__TCHAR_t* pDictionary) {
	FcFont_Metrics_t				mMetrics;
	FcError_t						mError;
	FcFont_Atlas_Config_t			mAtlasConfig;
	size_t							i;
	size_t                          mTotalWidth;
	size_t                          mArea;
	size_t                          mWidth;
	size_t                          mHeight;

	mError = FCUI_ERROR_NOERROR;
	memset(&mAtlasConfig, 0, sizeof(mAtlasConfig));

	FCUISAFECALL(mError, (pFont && pFontMSDF && pConfig && pDictionary), FCUI_ERROR_PARAMETERS);

	for (i = 0; pDictionary->mText[i][0]; i++);

	FCFONTSAFECALLF(mError, FcFont_Atlas_getFontAtlas(&pFontMSDF->mMSDF, pFont, pConfig->mPixelHeight, 8, &pDictionary->mText[0][0], i));

gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Font_Basic_MSDF_free(FcUI_Font_Basic_MSDF_t* pFont) {
	FcError_t mError;
	mError = FCFONT_ERROR_NOERROR;

	FCUISAFECALL(mError, (pFont), FCUI_ERROR_PARAMETERS);
	FcFont_Atlas_Free(&pFont->mMSDF);

gError:
	return mError;
}


#endif /* _FCUI_FONT_BASIC_SDF_H_ */
