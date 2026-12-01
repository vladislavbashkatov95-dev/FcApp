#ifndef _FCUI_ARRAY_H_
#define _FCUI_ARRAY_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Memory.h"
#include "FcUI/FcUI_Error.h"

#define FcUI_Array(n)	\
typedef struct _FcUI_Array_##n##_t {		\
	size_t mSize;							\
	size_t mOffsetData[n];					\
	size_t mSizeData[n];					\
	size_t mSizeBlock[n];					\
	FcUI_Memory_t* mMemory;					\
} FcUI_Array_##n##_t;						\
\
FCUIDEF FcError_t FcUI_Array_##n(FcUI_Array_##n##_t* pArray, size_t pSizeBlock[n]) {\
	size_t i, total_capacity; \
	FcError_t mError = FCUI_ERROR_NOERROR; \
	uint8_t mZero = 0; \
	if (!pArray || !pSizeBlock) return FCUI_ERROR_PARAMETERS; \
	\
	total_capacity = 0; \
	for (i = 0; i < (size_t)(n); i++) { \
		pArray->mSizeBlock[i] = pSizeBlock[i]; \
		pArray->mSizeData[i] = 0; \
		pArray->mOffsetData[i] = total_capacity; \
		total_capacity += pSizeBlock[i] * 4; \
	} \
	pArray->mSize = total_capacity; \
	pArray->mMemory = NULL; \
	mError = FcUI_Memory(&pArray->mMemory, total_capacity, 0); \
	if (mError) return mError; \
	for (i = 0; i < total_capacity; i++) { \
		FcUI_Memory_setData(pArray->mMemory, i, &mZero, 1); \
	} \
	return mError; \
} \
\
FCUIDEF uint8_t* FcUI_Array_get_##n##_i(FcUI_Array_##n##_t* pArray, size_t id, size_t i) { \
	if (!pArray || (id >= (size_t)(n)) || !pArray->mMemory) return NULL; \
	if (i * pArray->mSizeBlock[id] >= pArray->mSizeData[id]) return NULL; \
	return FcUI_Memory_getData(pArray->mMemory, pArray->mOffsetData[id] + (i * pArray->mSizeBlock[id]), pArray->mSizeBlock[id]); \
} \
\
FCUIDEF FcError_t FcUI_Array_##n##_free(FcUI_Array_##n##_t* pArray) { \
	if (!pArray) return FCUI_ERROR_PARAMETERS; \
	if (pArray->mMemory) FcUI_Memory_free(&pArray->mMemory); \
	memset(pArray, 0, sizeof(*pArray)); \
	return FCUI_ERROR_NOERROR; \
} \
\
FCUIDEF FcError_t FcUI_Array_add_##n##_i(FcUI_Array_##n##_t* pArray, size_t id, uint8_t* pData) { \
	FcError_t mError = FCUI_ERROR_NOERROR; \
	size_t current_sub_size, max_sub_capacity, i, target_write_pos; \
	if (!pArray || (id >= (size_t)(n)) || !pData) return FCUI_ERROR_PARAMETERS; \
	\
	current_sub_size = pArray->mSizeData[id]; \
	max_sub_capacity = (id == (size_t)(n) - 1) ? (pArray->mSize - pArray->mOffsetData[id]) : (pArray->mOffsetData[id + 1] - pArray->mOffsetData[id]); \
	\
	if (current_sub_size + pArray->mSizeBlock[id] > max_sub_capacity) { \
		FcUI_Memory_t* pNewMemory = NULL; \
		size_t new_total_size = pArray->mSize + pArray->mSizeBlock[id] * 4; \
		size_t new_offset = 0; \
		\
		mError = FcUI_Memory(&pNewMemory, new_total_size, 0); \
		if (mError) return mError; \
		\
		for (i = 0; i < (size_t)(n); i++) { \
			size_t old_offset = pArray->mOffsetData[i]; \
			size_t data_len = pArray->mSizeData[i]; \
			size_t block_alloc_size = pArray->mSizeBlock[i] * 4; \
			if (data_len + block_alloc_size < max_sub_capacity) { \
				block_alloc_size = max_sub_capacity; \
			} \
			if (i == id) { \
				block_alloc_size += pArray->mSizeBlock[id] * 4; \
			} \
			if (data_len > 0) { \
				uint8_t* src_ptr = FcUI_Memory_getData(pArray->mMemory, old_offset, data_len); \
				FcUI_Memory_setData(pNewMemory, new_offset, src_ptr, data_len); \
			} \
			pArray->mOffsetData[i] = new_offset; \
			new_offset += data_len + block_alloc_size; \
		} \
		pArray->mSize = new_total_size; \
		FcUI_Memory_free(&pArray->mMemory); \
		pArray->mMemory = pNewMemory; \
	} \
	\
	target_write_pos = pArray->mOffsetData[id] + pArray->mSizeData[id]; \
	mError = FcUI_Memory_setData(pArray->mMemory, target_write_pos, pData, pArray->mSizeBlock[id]); \
	if (mError) return mError; \
	\
	pArray->mSizeData[id] += pArray->mSizeBlock[id]; \
	return mError; \
}

																			

FcUI_Array(1)
FcUI_Array(2)
FcUI_Array(3)
FcUI_Array(4)

#endif //_FCUI_ARRAY_H_