#ifndef _FCUI_SETTING_H_
#define _FCUI_SETTING_H_

#include <math.h>
#include <stdint.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h> 
#include <wchar.h>

#define FCUIDEF static inline

#define FCUISAFECALL(Error, Function, Error_Code) if (!Function){	   \
													Error = Error_Code;\
													goto gError;	   \
												  }

#define FCUISAFECALLF(Error, Function) Error = Function; if (Error){\
													goto gError;	\
												  }
#define FCUISAFECALLIFF(mError, mLibError, Function, codeFunction)	{mLibError = Function;\
														if (mLibError){mError = codeFunction(mLibError);\
															if (mError)\
																goto gError;}}
#ifndef max
#define max(a,b) (((a) > (b)) ? (a) : (b))
#endif

#define min(a,b) (((a) < (b)) ? (a) : (b))


typedef FcError_t(*FCUICALLBACKPROC)(size_t type, void* pUI, void* pData1, void* pData2);

#endif //_FCUI_SETTING_H_