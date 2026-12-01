#ifndef _FCUI_FONT_H_
#define _FCUI_FONT_H_

#include "FcUI_Setting.h"
#include "FcUI_Error.h"
#include "FcUI_Object.h"
#include "FcUI_Window.h"
#include "FcUI_Algo/FcUI_Dictionary.h"
#include "FcUI_Font/FcUI_Font_Config.h"
#include "FcUI_Font/FcUI_Font_Basic.h"
#include "FcUI_Font/FcUI_Font_SDF.h"
#include "FcUI_Font/FcUI_Font_Curve2.h"

FCUIDEF FcError_t                FcUI_Font(FcUI_Font_t* pFont, FcUI_Object_t* pObject);
FCUIDEF FcImage_FcFont_RGBA_t*             FcUI_Font_getAtlas_Image(FcUI_Font_t* pFont);
FCUIDEF size_t                      FcUI_Font_getAtlas_NumberObject(FcUI_Font_t* pFont);
FCUIDEF FcError_t                FcUI_Font_free(FcUI_Font_t* pFont);

FCUIDEF FcError_t FcUI_Font(FcUI_Font_t* pFont, FcUI_Object_t* pObject) {
	size_t i, j, mOffset, total_chars;
	FcUI_Font_Config_t*                 mConfig;
	FcUI_Font_Config_t                  mFontSetting;
	FcUI_Button_t*                      mButton;
	FcUI_TextView_t*                    mTextView;
	FcUI_Dictionary_1__TCHAR_t          mDictionary;
	FcUI_Memory_t*                      mText;
	FcFont_TrueType_systemFonts_t*      mSystemFonts;
	bool                                mInit;
	FcError_t                           mError;
	_TCHAR*                             dst_text_ptr;

	const TCHAR*                        defaultFontName;

	mInit = false;
	mError = FCUI_ERROR_NOERROR;
	mSystemFonts = NULL;
	mText = NULL;
	mConfig = NULL;
	dst_text_ptr = NULL;
	defaultFontName = NULL;

	memset(&mDictionary, 0, sizeof(mDictionary));
	FCUISAFECALL(mError, (pFont), FCUI_ERROR_PARAMETERS);

	if (pObject && (mConfig = FcUI_Object_get_font_config(pObject, 0))) {
		memcpy(&mFontSetting, mConfig, sizeof(mFontSetting));
	} else {
		mFontSetting.mType = FCUI_FONT_ATLAS_SDF;
		mFontSetting.mData.mBasic.mPixelHeight = 64;
		mFontSetting.mDictionary[0] = 0;
		mFontSetting.mFontName[0] = 0;
	}

	FCUISAFECALLF(mError, FcFont_GetSystemFonts_malloc(&mSystemFonts));
	if (mSystemFonts) {
		for (i = 0; i < mSystemFonts->mNumberFonts; i++) {
			if (0 == _tcscmp(mSystemFonts->mFont[i].name, mFontSetting.mFontName)) {
				mError = FcFont(&pFont->mFont, mSystemFonts->mFont[i].data);
				if (mError) continue;
				mInit = true;
				break;
			}
		}

		if (!mInit) {
#if defined(__ANDROID__)
			defaultFontName = _T("Roboto-Regular.ttf");
#elif defined(__linux__) || defined(__gnu_linux__)
			defaultFontName = _T("DejaVuSans.ttf");
#elif defined(_WIN32) || defined(_WIN64)
			defaultFontName = _T("segoeui.ttf");
#endif
			if (defaultFontName != NULL) {
				for (i = 0; i < mSystemFonts->mNumberFonts; i++) {
					if (0 == _tcscmp(mSystemFonts->mFont[i].name, defaultFontName)) {
						mError = FcFont(&pFont->mFont, mSystemFonts->mFont[i].data);
						if (mError) continue;
						mInit = true;
						break;
					}
				}
			}

#if defined(__linux__) && !defined(__ANDROID__)
			if (!mInit) {
				for (i = 0; i < mSystemFonts->mNumberFonts; i++) {
					if (0 == _tcscmp(mSystemFonts->mFont[i].name, _T("LiberationSans-Regular.ttf"))) {
						mError = FcFont(&pFont->mFont, mSystemFonts->mFont[i].data);
						if (mError) continue;
						mInit = true;
						break;
					}
				}
			}
#endif
		}
	}

	if (!mInit && mSystemFonts) {
		for (i = 0; i < mSystemFonts->mNumberFonts; i++) {
			mError = FcFont(&pFont->mFont, mSystemFonts->mFont[i].data);
			if (mError) continue;
			mInit = true;
			break;
		}
	}

	if (mError) goto gError;

	switch (mFontSetting.mType) {
		case FCUI_FONT_NONE:
		default:
			break;

		case FCUI_FONT_ATLAS_MSDF:
		case FCUI_FONT_ATLAS_SDF:
		case FCUI_FONT_ATLAS:
			total_chars = 0;

			if (mFontSetting.mDictionary[0]) {
				for (j = 0; mFontSetting.mDictionary[j] && j < 256; j++);
				total_chars += j;
			}

			for (i = 0; (mButton = FcUI_Object_get_button(pObject, i)); i++) {
				if (mButton->mText) {
					for (j = 0; mButton->mText[j]; j++);
					total_chars += j;
				}
			}

			for (i = 0; (mTextView = FcUI_Object_get_textView(pObject, i)); i++) {
				if (mTextView->mText) {
					for (j = 0; mTextView->mText[j]; j++);
					total_chars += j;
				}
			}

			if (total_chars == 0) break;

			FCUISAFECALLF(mError, FcUI_Memory(&mText, (total_chars + 1) * sizeof(_TCHAR), sizeof(_TCHAR)));
			FCUISAFECALL(mError, mText, FCUI_ERROR_OOM);

			dst_text_ptr = (_TCHAR*)mText->mData;
			mOffset = 0;

			if (mFontSetting.mDictionary[0]) {
				for (j = 0; mFontSetting.mDictionary[j] && j < 256; j++);
				memcpy(&dst_text_ptr[mOffset], mFontSetting.mDictionary, j * sizeof(_TCHAR));
				mOffset += j;
			}

			for (i = 0; (mButton = FcUI_Object_get_button(pObject, i)); i++) {
				if (mButton->mText) {
					for (j = 0; mButton->mText[j]; j++);
					memcpy(&dst_text_ptr[mOffset], mButton->mText, j * sizeof(_TCHAR));
					mOffset += j;
				}
			}

			for (i = 0; (mTextView = FcUI_Object_get_textView(pObject, i)); i++) {
				if (mTextView->mText) {
					for (j = 0; mTextView->mText[j]; j++);
					memcpy(&dst_text_ptr[mOffset], mTextView->mText, j * sizeof(_TCHAR));
					mOffset += j;
				}
			}
			dst_text_ptr[mOffset] = 0;

			FCUISAFECALLF(mError, FcUI_Dictionary_1__TCHAR(&mDictionary, ( _TCHAR(*)[1] )mText->mData));

			if (mFontSetting.mType == FCUI_FONT_ATLAS_SDF) {
				FCUISAFECALLF(mError, FcUI_Font_Basic_SDF(&pFont->mFont, &pFont->mFontType.mBasicSDF, &mFontSetting.mData.mBasic, &mDictionary));
				pFont->mType = FCUI_FONT_ATLAS_SDF;
			}
			else if (mFontSetting.mType == FCUI_FONT_ATLAS_MSDF) {
				FCUISAFECALLF(mError, FcUI_Font_Basic_MSDF(&pFont->mFont, &pFont->mFontType.mBasicMSDF, &mFontSetting.mData.mBasic, &mDictionary));
				pFont->mType = FCUI_FONT_ATLAS_MSDF;
			}else {
				FCUISAFECALLF(mError, FcUI_Font_Basic(&pFont->mFont, &pFont->mFontType.mBasic, &mFontSetting.mData.mBasic, &mDictionary));
				pFont->mType = FCUI_FONT_ATLAS;
			}
			break;

		case FCUI_FONT_CURVE2:
		FCUISAFECALLF(mError, FcUI_Font_Curve2(&pFont->mFont, &pFont->mFontType.mCurve2, &mFontSetting.mData.mCurve2));
			pFont->mType = FCUI_FONT_CURVE2;
			break;
	}

	FcFont_GetSystemFonts_free(&mSystemFonts);
	FcUI_Memory_free(&mText);
	FCUISAFECALLF(mError, FcUI_Dictionary_1__TCHAR_free(&mDictionary));
	return mError;
gError:
	FcFont_GetSystemFonts_free(&mSystemFonts);
	FcUI_Memory_free(&mText);
	FcUI_Dictionary_1__TCHAR_free(&mDictionary);
	return mError;
}



FCUIDEF FcError_t FcUI_Font_free(FcUI_Font_t* pFont){
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, pFont, FCUI_ERROR_PARAMETERS);
    FcFont_free(&pFont->mFont);
    switch (pFont->mType){
        default:
        case FCUI_FONT_NONE:
            break;
		case FCUI_FONT_ATLAS_MSDF:
			FCUISAFECALLF(mError, FcUI_Font_Basic_MSDF_free(&pFont->mFontType.mBasicMSDF));
			break;
        case FCUI_FONT_ATLAS_SDF:
            FCUISAFECALLF(mError, FcUI_Font_Basic_SDF_free(&pFont->mFontType.mBasicSDF));
            break;
        case FCUI_FONT_ATLAS:
            FCUISAFECALLF(mError, FcUI_Font_Basic_free(&pFont->mFontType.mBasic));
            break;
        case FCUI_FONT_CURVE2:
            FCUISAFECALLF(mError, FcUI_Font_Curve2_free(&pFont->mFontType.mCurve2));
            break;
    }

gError:
    return mError;
}

#endif //_FCUI_FONT_H_