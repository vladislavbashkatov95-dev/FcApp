#ifndef _FCLIBS_H_
#define _FCLIBS_H_

#define _FCLIBS_ERROR_PARSER	1000000
#define _FCLIBS_ERROR_FILE		2000000
#define _FCLIBS_ERROR_THREAD	3000000
#define _FCLIBS_ERROR_FONT		4000000
#define _FCLIBS_ERROR_UI		5000000
#define _FCLIBS_ERROR_WINDOW	6000000
#define _FCLIBS_ERROR_AUDIO		7000000
#define _FCLIBS_ERROR_NN		8000000


typedef enum FcError_e {
	FCERROR_NOERROR,
	FCERROR_INVALID_ARGUMENT,
	FCERROR_FCNN,
	FCERROR_MALLOC_OOM
}FcError_e;

#include "FcLibs/FcLibs_config.h"

#include "FcMemory.h"
#include "FcNN.h"
#include "FcAudio.h"
#include "FcColor.h"
#include "FcThread.h"
#include "FcWindow.h"
#include "FcFile.h"
#include "FcLib.h"
#include "FcImage.h"
#include "FcMath.h"
#include "FcFont.h"
#include "FcUI.h"


#include "FcGame.h"
#include "FcBot.h"


#include "FcLibs/FcLibs_Platform.h"


#endif //_FCLIBS_H_
