#ifndef _FCUI_LIST_H_
#define _FCUI_LIST_H_

#include "FcUI/FcUI_Setting.h"
#include "FcUI/FcUI_Error.h"
#include "FcUI/FcUI_Memory.h"

typedef struct _FcUI_List_data_t FcUI_List_data_t;

struct _FcUI_List_data_t{
    size_t              mID;
    FcUI_List_data_t*   mNext;
    uint8_t             mData[1];
};

typedef struct _FcUI_List_t{
    size_t            mCounter;
    FcUI_List_data_t* mCurrent;
}FcUI_List_t;

FCUIDEF FcError_t FcUI_List(FcUI_List_t* pList);
FCUIDEF FcError_t FcUI_List_push(FcUI_List_t* pList, void* pData, size_t length, size_t id);
FCUIDEF void* FcUI_List_find(FcUI_List_t* pList, size_t id, size_t i);
FCUIDEF FcError_t FcUI_List_free(FcUI_List_t* pList);

FCUIDEF FcError_t FcUI_List(FcUI_List_t* pList){
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pList), FCUI_ERROR_PARAMETERS);
    if (pList->mCounter){
        FCUISAFECALLF(mError, FcUI_List_free(pList));
    }
    pList->mCounter = 0;
    pList->mCurrent = NULL;
    gError:
    return mError;
}

FCUIDEF FcError_t FcUI_List_push(FcUI_List_t* pList, void* pData, size_t length, size_t id){
    size_t i;
    //size_t t = offsetof(FcUI_List_data_t, mData);
    FcUI_List_data_t* mListCurrent, **mListNext;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pList && pData), FCUI_ERROR_PARAMETERS);
    mListNext = &pList->mCurrent;
    for (i = 0; i < pList->mCounter; i++){
        mListNext = &(*mListNext)->mNext;
    }
    mListCurrent = (FcUI_List_data_t*)malloc(length + sizeof(FcUI_List_data_t));
    if (mListCurrent) {
        (mListCurrent)->mID = id;
        (mListCurrent)->mNext = NULL;
        memcpy((mListCurrent)->mData, pData, length);
        *mListNext = mListCurrent;
        pList->mCounter++;
    }
    gError:
    return mError;
}

FCUIDEF void* FcUI_List_find(FcUI_List_t* pList, size_t id, size_t i){
    size_t j, mCounter;
    FcUI_List_data_t *mListCurrent;
    void* mResult = NULL;
    FCUISAFECALL(mResult, (pList), NULL);
    mListCurrent = pList->mCurrent;
    for (j = 0, mCounter = pList->mCounter; j < mCounter; j++){
        if (mListCurrent->mID == id) {
            if (i == 0){
                j = mCounter;
                mResult = mListCurrent->mData;
            }
            i--;
        }
        mListCurrent = mListCurrent->mNext;
    }
    gError:
    return mResult;
}

FCUIDEF FcError_t FcUI_List_free(FcUI_List_t* pList){
    size_t i;
    FcUI_List_data_t* mListNext, *mListCurrent;
    FcError_t mError = FCUI_ERROR_NOERROR;
    FCUISAFECALL(mError, (pList), FCUI_ERROR_PARAMETERS);
    mListCurrent = pList->mCurrent;
    for (i = 0; i < pList->mCounter; i++){
        if (mListCurrent){
            mListNext = mListCurrent->mNext;
            free(mListCurrent);
            mListCurrent = mListNext;
        }
    }
    memset(pList, 0, sizeof(*pList));
    gError:
    return mError;
}

#endif //_FCUI_LIST_H_