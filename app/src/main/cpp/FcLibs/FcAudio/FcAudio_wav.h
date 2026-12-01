#ifndef _FCAUDIO_WAV_H_
#define _FCAUDIO_WAV_H_

#include "../FcLibs/FcLibs_config.h"
#include "FcFile.h"

#pragma pack(push, 1)
typedef struct _FcAudio_WAV_Header_t {
	char		chunkID[4];
	uint32_t    chunkSize;
	char		format[4];
	char		subchunk1ID[4];
	uint32_t    subchunk1Size;
	uint16_t    audioFormat;
	uint16_t    numChannels;
	uint32_t    sampleRate;
	uint32_t    byteRate;
	uint16_t    blockAlign;
	uint16_t    bitsPerSample;
	char		subchunk2ID[4];
	uint32_t    subchunk2Size;
}FcAudio_WAV_Header_t;
#pragma pack(pop)

typedef struct _FcAudio_WAV_t {
	uint16_t    wFormatTag;
	uint16_t    nChannels;
	uint32_t    nSamplesPerSec;
	uint32_t    nAvgBytesPerSec;
	uint16_t    nBlockAlign;
	uint16_t    wBitsPerSample;
	uint16_t    cbSize;
	size_t		mDataSize;
	uint8_t		mData[1];
}FcAudio_WAV_t;

FCDEF FcError_t FcAudio_WAV(FcAudio_WAV_t** pFile, const _TCHAR* pFilename);
FCDEF FcError_t FcAudio_WAV_Header(FcAudio_WAV_Header_t* pHeader, FcFile_t* pFile, const _TCHAR* pFilename);
FCDEF FcError_t FcAudio_WAV_Close(FcFile_t* pFile);
FCDEF void FcAudio_WAV_free(FcAudio_WAV_t** pFile);

FCDEF FcError_t FcAudio_WAV(FcAudio_WAV_t** pFile, const _TCHAR* pFilename) {
    FcAudio_WAV_Header_t* mHeader;
    FcFile_t mFile;
    FcError_t mError;
    size_t totalAllocSize;

    unsigned char* pFileData;
    size_t fileSize;
    size_t offset;
    size_t dataOffset;
    ptrdiff_t dataSize;
    int dataChunkFound;

    mError = FCERROR_NOERROR;
    dataChunkFound = 0;
    dataOffset = 0;
    dataSize = 0;

    FCLIBSSAFECALL(mError, (pFile), FCERROR_AUDIO_INVALID_PARAM);
    *pFile = NULL;

    FCLIBSSAFECALLF(mError, FcFile(&mFile, pFilename));

    FCLIBSSAFECALL(mError, (mFile.mSize >= 36), FCERROR_AUDIO_INVALID_FILE);

    pFileData = (unsigned char*)mFile.memory.ptr8;
    fileSize = mFile.mSize;
    mHeader = (FcAudio_WAV_Header_t*)pFileData;

    if (strncmp((const char*)mHeader->chunkID, "RIFF", 4) != 0 ||
        strncmp((const char*)mHeader->format, "WAVE", 4) != 0 ||
        strncmp((const char*)mHeader->subchunk1ID, "fmt ", 4) != 0) {
        mError = FCERROR_AUDIO_INVALID_FILE;
        goto gError;
    }
    offset = 12 + 8 + mHeader->subchunk1Size;

    while (offset + 8 <= fileSize) {
        const char* chunkID = (const char*)(pFileData + offset);
        int chunkSize = *(int*)(pFileData + offset + 4);

        if (strncmp(chunkID, "data", 4) == 0) {
            dataOffset = offset + 8; 
            dataSize = chunkSize;
            dataChunkFound = 1;
            break; 
        }

        offset += 8 + ((chunkSize + 1) & ~1);
    }

    if (!dataChunkFound) {
        mError = FCERROR_AUDIO_INVALID_FILE;
        goto gError;
    }

    FCLIBSSAFECALL(mError, (fileSize >= dataOffset + dataSize), FCERROR_AUDIO_INVALID_FILE);

    totalAllocSize = (sizeof(FcAudio_WAV_t) - 1) + dataSize;
    *pFile = (FcAudio_WAV_t*)malloc(totalAllocSize);
    FCLIBSSAFECALL(mError, (*pFile), FCERROR_AUDIO_MEMORY_ALLOC);

    (*pFile)->wFormatTag = mHeader->audioFormat;
    (*pFile)->nChannels = mHeader->numChannels;
    (*pFile)->nSamplesPerSec = mHeader->sampleRate;
    (*pFile)->nAvgBytesPerSec = mHeader->byteRate;
    (*pFile)->nBlockAlign = mHeader->blockAlign;
    (*pFile)->wBitsPerSample = mHeader->bitsPerSample;
    (*pFile)->cbSize = 0;
    (*pFile)->mDataSize = dataSize;

    memcpy((*pFile)->mData, pFileData + dataOffset, dataSize);

gError:
    FcFile_Free(&mFile);
    return mError;
}

FCDEF FcError_t FcAudio_WAV_Header(FcAudio_WAV_Header_t* pHeader, FcFile_t* pFile, const _TCHAR* pFilename) {
	FcError_t mError;
	mError = FCERROR_AUDIO_NOERROR;
	FCLIBSSAFECALL(mError, (pFile && pFilename && pHeader), FCERROR_AUDIO_INVALID_PARAM);
	FCLIBSSAFECALLF(mError, FcFile(pFile, pFilename));
	FCLIBSSAFECALL(mError, (pFile->mSize >= sizeof(FcAudio_WAV_Header_t)), FCERROR_AUDIO_INVALID_FILE);
	memcpy(pHeader, pFile->memory.ptr8, sizeof(FcAudio_WAV_Header_t));
	if (strncmp(pHeader->chunkID, "RIFF", 4) != 0 ||
		strncmp(pHeader->format, "WAVE", 4) != 0 ||
		strncmp(pHeader->subchunk1ID, "fmt ", 4) != 0 ||
		strncmp(pHeader->subchunk2ID, "data", 4) != 0) {
		mError = FCERROR_AUDIO_INVALID_FILE;
		goto gError;
	}

gError:
	return mError;
}

FCDEF FcError_t FcAudio_WAV_Close(FcFile_t* pFile) {
	FcError_t mError = FCERROR_NOERROR;
	if (pFile) {
		FcFile_Free(pFile);
	}
	return mError;
}

FCDEF void FcAudio_WAV_free(FcAudio_WAV_t** pFile) {
	if (pFile && *pFile) {
		free(*pFile);
		*pFile = NULL;
	}
}
#endif //_FCAUDIO_WAV_H_