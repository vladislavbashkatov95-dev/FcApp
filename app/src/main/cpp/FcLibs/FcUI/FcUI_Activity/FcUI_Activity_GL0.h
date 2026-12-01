#ifndef _FCUI_ACTIVITY_GL0_H_
#define _FCUI_ACTIVITY_GL0_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_View.h"

typedef struct _FcUI_Activity_GL0_t {
	FcUI_View_Graphics_GL_0_t* mGL0;
	FcUI_Config_t* mTypeConfig;
	FcUI_Font_t* mFont;
}FcUI_Activity_GL0_t;

#include "FcUI_Activity_TextView_GL0.h"
#include "FcUI_Activity_RadioButton_GL0.h"
#include "FcUI_Activity_Slider_GL0.h"
#include "FcUI_Activity_TweakBar_GL0.h"

FCUIDEF FcError_t FcUI_Activity_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_t* pView);
FCUIDEF FcError_t FcUI_Activity_GL0_free(FcUI_Activity_GL0_t* pActivity);
FCUIDEF FcError_t FcUI_Activity_Graphics_GL_0_mouse(bool* pActivitySelect, FcUI_Activity_GL0_t* pView, void* pUI, FcUI_Window_t* pWindow, FcUI_View_Field_t* pField, uint32_t mouseKeyCode, uint32_t x, uint32_t y);
FCUIDEF FcError_t FcUI_Activity_Graphics_GL_0_keyboard(FcUI_Activity_GL0_t* pView, uint32_t keyCode, uint32_t keyEvent);

FCUIDEF FcError_t FcUI_Activity_GL0(FcUI_Activity_GL0_t* pActivity, FcUI_View_t* pView) {
	size_t i, j, mNumberObjects;
	FcUI_View_Info_t* mInfo;
	float (*mVertex)[6][3][4];
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pActivity && pView), FCUI_ERROR_PARAMETERS);
	pActivity->mGL0 = &pView->mData.mGraphics_GL_0;
	pActivity->mTypeConfig = pView->mConfig;
	pActivity->mFont = pView->mFont;
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Activity_GL0_free(FcUI_Activity_GL0_t* pActivity) {
	FcError_t mError = FCUI_ERROR_NOERROR;
	FCUISAFECALL(mError, (pActivity), FCUI_ERROR_PARAMETERS);
	memset(pActivity, 0, sizeof(*pActivity));
gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Activity_Graphics_GL_0_mouse(bool* pActivitySelect, FcUI_Activity_GL0_t* pView, void* pUI, FcUI_Window_t* pWindow, FcUI_View_Field_t* pField, uint32_t mouseKeyCode, uint32_t x, uint32_t y) {
	size_t i;
	size_t mClientWidth;
	size_t mClientHeight;
	FCUICALLBACKPROC mCallback;
	FCUI_OBJECT mTypeObject;
	FcUI_Object_u* mObject;
	void* mCallbackData;
	FcUI_View_Info_t* mViewInfo;
	FcError_t mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pActivitySelect && pView && pUI && pWindow && pField), FCUI_ERROR_PARAMETERS);
	mClientWidth = FcWindow_getClientWidth(FcUI_Window_getWindow(pWindow));
	mClientHeight = FcWindow_getClientHeight(FcUI_Window_getWindow(pWindow));
	mCallback = NULL;
	*pActivitySelect = false;

	if ((mouseKeyCode) == FCWINDOW_MOUSE_Left_PRESS) {
		mViewInfo = NULL;
		if (y < pField->mHeight && x < pField->mWidth)
			mViewInfo = pField->mField[y * pField->mWidth + x];

		if (mViewInfo) {
			mViewInfo->mSelect = true;
			mCallback = mViewInfo->mCallback;
			if (mCallback) {
				mTypeObject = mViewInfo->mTypeObject;
				mObject = &mViewInfo->mObject;
				mCallbackData = mViewInfo->mData;
			}
			switch (mViewInfo->mTypeObject) {
			case FCUI_OBJECT_BUTTON:
				//FcUI_Activity_Button_mouse_GL0(pView, mViewInfo, pField, touchKeyCode, x, y);
				break;
            case FCUI_OBJECT_SLIDER:
                FcUI_Activity_Slider_mouse_GL0(pView, mViewInfo, pField, mouseKeyCode, x, y);
                break;
			case FCUI_OBJECT_TEXTVIEW:
				FcUI_Activity_TextView_mouse_GL0(pView, mViewInfo, pField, mouseKeyCode, x, y);
				break;
			case FCUI_OBJECT_RADIOBUTTON:
				FcUI_Activity_RadioButton_mouse_GL0(pView, mViewInfo, pField, mouseKeyCode, x, y);
				break;

			}
			FcUI_View_Field_Info_init(pField, mViewInfo);
		}
		if (mCallback) {
			FCUISAFECALLF(mError, mCallback(mTypeObject, pUI, mObject, mCallbackData));
			*pActivitySelect = true;
		}
	}
	//else if ((touchKeyCode & FCWINDOW_MOUSE_Left_RELEASE) == FCWINDOW_MOUSE_Left_RELEASE) {
	//	for (i = 0; i < pView->mGL0->mNumberObjects; i++)
	//		pView->mGL0->mDrawElement2Info[i].mSelect = false;
	//	FcUI_View_Field_init(pField, pView->mGL0->mDrawElement2Info, pView->mGL0->mNumberObjects);
	//}

gError:
	return mError;
}


FCUIDEF FcError_t FcUI_Activity_Graphics_GL_0_touch(bool* pActivitySelect, FcUI_Activity_GL0_t* pView, void* pUI, FcUI_Window_t* pWindow, FcUI_View_Field_t* pField, uint32_t touchKeyCode, uint32_t x, uint32_t y) {
	size_t i;
	size_t mClientWidth;
	size_t mClientHeight;
	FCUICALLBACKPROC mCallback;
	FCUI_OBJECT mTypeObject;
	FcUI_Object_u* mObject;
	void* mCallbackData;
	FcUI_View_Info_t* mViewInfo;
	FcError_t mError = FCUI_ERROR_NOERROR;

	FCUISAFECALL(mError, (pActivitySelect && pView && pUI && pWindow && pField), FCUI_ERROR_PARAMETERS);
	mClientWidth = FcWindow_getClientWidth(FcUI_Window_getWindow(pWindow));
	mClientHeight = FcWindow_getClientHeight(FcUI_Window_getWindow(pWindow));
	mCallback = NULL;
	*pActivitySelect = false;

	if ((touchKeyCode) == FCWINDOW_TOUCH_TAP_PRESS) {
		mViewInfo = NULL;
		if (y < pField->mHeight && x < pField->mWidth)
			mViewInfo = pField->mField[y * pField->mWidth + x];

		if (mViewInfo) {
			mViewInfo->mSelect = true;
			mCallback = mViewInfo->mCallback;
			if (mCallback) {
				mTypeObject = mViewInfo->mTypeObject;
				mObject = &mViewInfo->mObject;
				mCallbackData = mViewInfo->mData;
			}
			switch (mViewInfo->mTypeObject) {
				case FCUI_OBJECT_BUTTON:
					//FcUI_Activity_Button_mouse_GL0(pView, mViewInfo, pField, touchKeyCode, x, y);
					break;
				case FCUI_OBJECT_SLIDER:
					FcUI_Activity_Slider_mouse_GL0(pView, mViewInfo, pField, touchKeyCode, x, y);
					break;
				case FCUI_OBJECT_TEXTVIEW:
					FcUI_Activity_TextView_mouse_GL0(pView, mViewInfo, pField, touchKeyCode, x, y);
					break;
				case FCUI_OBJECT_RADIOBUTTON:
					FcUI_Activity_RadioButton_mouse_GL0(pView, mViewInfo, pField, touchKeyCode, x, y);
					break;

			}
			FcUI_View_Field_Info_init(pField, mViewInfo);
		}
		if (mCallback) {
			FCUISAFECALLF(mError, mCallback(mTypeObject, pUI, mObject, mCallbackData));
			*pActivitySelect = true;
		}
	}

	gError:
	return mError;
}

FCUIDEF FcError_t FcUI_Activity_Graphics_GL_0_keyboard(FcUI_Activity_GL0_t* pView, uint32_t keyCode, uint32_t keyEvent) {
	size_t i, j, mCount;
	TCHAR* mText;
	FcFont_Atlas_Config_t	   mConfig;
	FcUI_View_Graphics_GL_0_t* mView;
	FcUI_Dictionary_1__TCHAR_t  mDictionary;
	FcError_t mError = FCUI_ERROR_NOERROR;
	mText = NULL;
	FCUISAFECALL(mError, pView, FCUI_ERROR_PARAMETERS);
	mView = pView->mGL0;
	switch (keyEvent) {
	
	case FCWINDOW_KEYBOARD_PRESS:
		for (i = 0; i < mView->mNumberObjects; i++) {
			if (mView->mDrawElement2Info[i].mSelectableKeyboard) {
				if (mView->mDrawElement2Info[i].mSelect) {
					switch (mView->mDrawElement2Info[i].mTypeObject) {
					case FCUI_OBJECT_BUTTON:
						break;
					case FCUI_OBJECT_TEXTVIEW:
						FcUI_Activity_TextView_keyboard_GL0(pView, &mView->mDrawElement2Info[i], keyCode);
						//FcUI_Activity_TextView_appendSymbol_GL0();
						break;
					}
					/*mCount = FcUI_Font_getAtlas_NumberObject(pView->mFont);
					mData = FcUI_Font_getAtlas_GetTable(pView->mFont);
					for (i = 0; i < mCount; i++) {
						if (keyCode == mData[i].mID) {
							break;
						}
					}
					if (i == mCount) {
						mText = (TCHAR*)malloc((mCount + 2) * sizeof(TCHAR));
						if (!mText) goto gError;

						for (i = 0; i < mCount; i++) {
							mText[i] = mData[i].mID;
						}
						mText[i + 0] = keyCode;
						mText[i + 1] = 0;

						mConfig = *FcFont_Atlas_getConfig(&pView->mFont->mFontType.mBasicSDF.mSDF);
						////mView->mDrawElement2Info[i].mTypeObject;
						FCUISAFECALLF(mError, FcUI_Dictionary_1_TCHAR(&mDictionary, (TCHAR(*)[1]) &mText));
						mConfig.mText = &mDictionary.mText[0][0];

						//FcFont_Atlas_sdf_free(&pView->mFont->mFontType.mBasicSDF.mSDF);
						//FcFont_Atlas_sdf(&pView->mFont->mFontType.mBasicSDF.mSDF, &mConfig);

					}*/
				}
			}
		}


	}
gError:
	if (mText) free(mText);
	return mError;
}

#endif //_FCUI_ACTIVITY_GL0_H_