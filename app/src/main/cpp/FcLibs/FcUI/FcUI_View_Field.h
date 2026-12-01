#ifndef _FCUI_VIEW_FIELD_H_
#define _FCUI_VIEW_FIELD_H_

#include "FcUI_VIew_Field/FcUI_View_Field_Config.h"

FCUIDEF FcError_t FcUI_View_Field(void* pUI, void* pConfig);
FCUIDEF void FcUI_View_Field_init(FcUI_View_Field_t* pViewField, FcUI_View_Info_t* pInfo, size_t numberInfo);
FCUIDEF FcError_t FcUI_View_Field_free(FcUI_View_Field_t* pView);


FCUIDEF void FcUI_View_Field_init(FcUI_View_Field_t* pViewField, FcUI_View_Info_t* pInfo, size_t numberInfo) {
	size_t x, y, i, mWidth, mHeight;
	mWidth = pViewField->mWidth;
	mHeight = pViewField->mHeight;
	for (i = 0; i < mHeight * mWidth; i++)
		pViewField->mField[i] = NULL;

	for (i = 0; i < numberInfo; i++) {
		for (y = pInfo[i].mBBOX_y0; y < pInfo[i].mBBOX_y1; y++) {
			for (x = pInfo[i].mBBOX_x0; x < pInfo[i].mBBOX_x1; x++) {
				if (y < mHeight && x < mWidth) {
					pViewField->mField[y * mWidth + x] = &pInfo[i];
				}
			}
		}
	}
}

FCUIDEF void FcUI_View_Field_Info_init(FcUI_View_Field_t* pViewField, FcUI_View_Info_t* pInfo) {
	size_t x, y, i, mWidth;
	mWidth = pViewField->mWidth;

	for (y = pInfo->mBBOX_y0; y < pInfo->mBBOX_y1; y++) {
		for (x = pInfo->mBBOX_x0; x < pInfo->mBBOX_x1; x++) {
			pViewField->mField[y * mWidth + x] = pInfo;
		}
	}
}


#endif //_FCUI_VIEW_FIELD_H_