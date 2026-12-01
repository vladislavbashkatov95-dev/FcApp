#ifndef _FCUI_FONT_CURVE2_H_
#define _FCUI_FONT_CURVE2_H_


#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"

#include "FcUI_Font_Config.h"
#include "FcFont.h"
#include "FcUI/FcUI_Texture.h"
#include "FcUI/FcUI_Window.h"



FCUIDEF FcError_t	FcUI_Font_Curve2(FcFont_t* pFont, FcUI_Font_Curve2_t* pFontCurve2, const FcUI_Font_Curve2_Config_t* pConfig);
FCUIDEF FcError_t	FcUI_Font_Curve2_free(FcUI_Font_Curve2_t* pFont);



FCUIDEF FcError_t	FcUI_Font_Curve2(FcFont_t* pFont, FcUI_Font_Curve2_t* pFontCurve2, const FcUI_Font_Curve2_Config_t* pConfig) {
	FcError_t mError;

	size_t							i;
	mError							= FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pFont && pFontCurve2 && pConfig), FCUI_ERROR_PARAMETERS);

gError:
	return mError;
}


FCUIDEF FcError_t FcUI_Font_Curve2_free(FcUI_Font_Curve2_t* pFont) {
	FcError_t mError;
	mError = FCUI_ERROR_NOERROR;
	if (!pFont) {
		mError = FCUI_ERROR_PARAMETERS;
		goto gError;
	}

gError:
	return mError;
}

#endif //_FCUI_FONT_CURVE2_H_