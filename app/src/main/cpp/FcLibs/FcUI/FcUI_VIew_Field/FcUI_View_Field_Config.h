#ifndef _FCUI_VIEW_FIELD_CONFIG_H_
#define _FCUI_VIEW_FIELD_CONFIG_H_

#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_View.h"
#include "FcMath.h"

typedef struct _FcUI_View_Field_t {
	size_t mWidth;
	size_t mHeight;
	FcUI_Window_t* pWindow;
	FcUI_View_Info_t** mField;
	
}FcUI_View_Field_t;


#endif