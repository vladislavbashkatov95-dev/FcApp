#ifndef WINDOWS_X11_FCWINDOW_CONFIG_H
#define WINDOWS_X11_FCWINDOW_CONFIG_H

#include "FcWindow/FcConfig.h"

typedef struct FcWindow_config_t {
	size_t mHeight;
	size_t mWidth;
	ptrdiff_t mX;
	ptrdiff_t mY;
	FcError_t(*mCallbackWindow)(size_t uMSG, size_t wParam, size_t lParam, void* pData);
	void* mCallbackData;
}FcWindow_config_t;

#endif //WINDOWS_X11_FCWINDOW_CONFIG_H
