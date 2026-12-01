#ifndef _FCUI_DICTIONARY_H_
#define _FCUI_DICTIONARY_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI_Array.h"

#define FCUI_DICTIONARY(type, vectorLength, TYPE_MAX)	\
typedef struct _FcUI_Dictionary_##vectorLength##_##type##_t {	\
	size_t	mLength;							\
	size_t	mArrayLength;						\
	type   (*mText)[vectorLength];				\
}FcUI_Dictionary_##vectorLength##_##type##_t;					\
FCUIDEF size_t FcUI_Dictionary_InsertionSort_##vectorLength##_##type(type (*pArray)[vectorLength], ptrdiff_t length) {\
	ptrdiff_t i, j, id, mCompare;															   \
	type mKey[vectorLength];															   \
	for (i = 1; i < length; i++) {															   \
		for (id = 0; id < vectorLength; id++)												   \
			mKey[id] = pArray[i][id];														   \
		j = i - 1;																			   \
		do {																				   \
			for (id = vectorLength - 1, mCompare = 0; id >= 0 && mCompare == 0; id--)		   \
				mCompare = mKey[id] - pArray[j][id];										   \
			if (mCompare < 0) {																   \
				for (id = 0; id < vectorLength; id++)										   \
					pArray[j + 1][id] = pArray[j][id];										   \
				j--;																		   \
			}																				   \
			else if (mCompare == 0) {														   \
				for (size_t k = j + 1; k < i; k++)											   \
					for (id = 0; id < vectorLength; id++)									   \
						pArray[k][id] = pArray[k + 1][id];									   \
				for (id = 0; id < vectorLength; id++)										   \
					mKey[id] = TYPE_MAX;													   \
				j = i - 1;																	   \
			}																				   \
		} while (j >= 0 && mCompare < 0);													   \
		for (id = 0; id < vectorLength; id++)												   \
			pArray[j + 1][id] = mKey[id];													   \
	}																						   \
	for (i = 0; i < length; i++) {															   \
		for (j = 0; j < vectorLength; j++) {                                                       \
            if (pArray[i][j] == TYPE_MAX)                                                       \
                break;                                            									\
        }                                              \
	}																						   \
	return i;																				   \
}																							   \
FCUIDEF FcError_t FcUI_Dictionary_##vectorLength##_##type(FcUI_Dictionary_##vectorLength##_##type##_t* pDictionary, type (*pText)[vectorLength]) {\
	size_t i, j, mCompare;																														  \
	FcError_t mError;																														  \
	FCUISAFECALL(mError, pDictionary, FCUI_ERROR_PARAMETERS);																					  \
	mError = FCUI_ERROR_NOERROR;																												  \
	i = j = 0;																																	  \
	if (pText)																																	  \
	for (i = 0, mCompare = 1; mCompare; i++)																									  \
		for (mCompare = j = 0; j < vectorLength; j++) {																							  \
			mCompare += (pText[i][j] ? 1 : 0);																									  \
		}																																		  \
	pDictionary->mText = (type(*)[vectorLength])calloc(1, (i + 1) * vectorLength * sizeof(type));												  \
	FCUISAFECALL(mError, pDictionary->mText, FCUI_ERROR_OOM);																					  \
	pDictionary->mArrayLength = i;																												  \
	for (i = 0; i < pDictionary->mArrayLength; i++)																								  \
		for (j = 0; j < vectorLength; j++)																										  \
			pDictionary->mText[i][j] = pText[i][j];																								\
	i = i == 0 ? 0 : i - 1;																														\
	pDictionary->mLength = FcUI_Dictionary_InsertionSort_##vectorLength##_##type(pDictionary->mText, i);										\
gError:																																			  \
	return mError;																																  \
}																																				  \
FCUIDEF type(*FcUI_Dictionary_##vectorLength##_##type##_get(FcUI_Dictionary_##vectorLength##_##type##_t* pDictionary))[vectorLength] {		\
	return pDictionary ? pDictionary->mText : NULL;																							\
}																											\
FCUIDEF size_t FcUI_Dictionary_##vectorLength##_##type##_getLength(FcUI_Dictionary_##vectorLength##_##type##_t* pDictionary) {			\
	return pDictionary ? pDictionary->mLength : 0;																							\
}																											\
FCUIDEF FcError_t FcUI_Dictionary_##vectorLength##_##type##_free(FcUI_Dictionary_##vectorLength##_##type##_t* pDictionary) {				\
	FcError_t mError = FCUI_ERROR_NOERROR;																\
	FCUISAFECALL(mError, pDictionary, FCUI_ERROR_PARAMETERS);												\
	free(pDictionary->mText);																				\
	memset(pDictionary, 0, sizeof(*pDictionary));															\
gError:																										\
	return mError;																							\
}


FCUI_DICTIONARY(double, 2, DBL_MAX);
FCUI_DICTIONARY(float, 2, FLT_MAX);
FCUI_DICTIONARY(size_t, 2, SIZE_MAX);
FCUI_DICTIONARY(ptrdiff_t, 2, PTRDIFF_MAX);
FCUI_DICTIONARY(_TCHAR, 2, ((sizeof(_TCHAR) == 2) ? 0xffff : (size_t)0xff));

FCUI_DICTIONARY(_TCHAR, 1, ((sizeof(_TCHAR) == 2) ? 0xffff : (size_t)0xff));
FCUI_DICTIONARY(ptrdiff_t, 1, PTRDIFF_MAX);



#endif //_FCUI_DICTIONARY_H_
