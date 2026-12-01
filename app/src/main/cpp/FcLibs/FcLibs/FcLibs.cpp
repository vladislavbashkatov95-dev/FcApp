
#include "FcLibs.h"


#include "FcWindow/FcAlgo_ProducerConsumer.c"
#include "FcWindow/FcStatic/FcStatic.c"
#include "FcUI/FcUI.c"

//FcError_e FcError(size_t mCodeError) {
//	const char* mText;
//	FcError_e mError = FCERROR_NOERROR;
//	mText = NULL;
//	switch ((FcUI_Error_e)mCodeError) {
//		FCPARSER_ERROR_SWITCH(mError, FCERROR_);
//		FCTHREAD_ERROR_SWITCH(mError, FCERROR_, );
//		FCFILE_ERROR_SWITCH(mError, FCERROR_);
//		FCFONT_ERROR_SWITCH(mError, FCERROR_, );
//		FCUI_ERROR_SWITCH(mError, FCERROR_);
//		FCWINDOW_ERROR_SWITCH(mError, FCERROR_, );
//	}
//	return mError;
//}
//
//const char* FcError_getText(FcError_e mCodeError) {
//	const char* mError = NULL;
//	switch (mCodeError) {
//		FCPARSER_ERROR_SWITCH_TEXT(mError, FCERROR_, );
//		FCTHREAD_ERROR_SWITCH_TEXT(mError, FCERROR_, );
//		FCFILE_ERROR_SWITCH_TEXT(mError, FCERROR_);
//		FCFONT_ERROR_SWITCH_TEXT(mError, FCERROR_, );
//		FCUI_ERROR_SWITCH_TEXT(mError, FCERROR_);
//		FCWINDOW_ERROR_SWITCH_TEXT(mError, FCERROR_, );
//	}
//	//int e  = GetLastError();
//	return mError;
//
//}