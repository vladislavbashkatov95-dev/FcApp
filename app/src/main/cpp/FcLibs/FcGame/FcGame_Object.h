
#ifndef __FCGAME_OBJECT_H__
#define __FCGAME_OBJECT_H__

#include "FcFile.h"

typedef struct FcGame_Object_t {
	size_t			mVertexLength;
	FcVec8f_t* mVertexData;
}FcGame_Object_t;

FCDEF FcError_t FcGame_Object_read(FcGame_Object_t* pObject, const _TCHAR* pFileBlender);
FCDEF FcError_t FcGame_Object_free(FcGame_Object_t* pObject);

FCDEF FcError_t FcGame_Object_GetVertices_read(FcGame_Object_t* pObject,
	const FcVec3f_t* pPositions,
	const FcVec2f_t* pTCoords,
	const FcVec3f_t* pNormals,
	size_t pPositionLength,
	size_t pTextureLength,
	size_t pNormalsLength,
	FcFile_Reader_t* pReader);

FCDEF FcError_t FcGame_Object_read(FcGame_Object_t* pObject, const _TCHAR* pFileBlender) {
	size_t mVertexTableLength;
	size_t mTextureTableLength;
	size_t mNormalTableLength;
	float x, y, z;
	FcVec3f_t* mVertexTable;
	FcVec2f_t* mTextureTable;
	FcVec3f_t* mNormalTable;
	FcFile_t mFile;
	FcFile_Reader_t mReader;
	FcError_t mError = FCERROR_NOERROR;
	memset(&mFile, 0, sizeof(mFile));
	mVertexTable = NULL; mTextureTable = NULL; mNormalTable = NULL;
	FCLIBSSAFECALL(mError, (pObject && pFileBlender), FCERROR_INVALID_ARGUMENT);
	FCLIBSSAFECALLF(mError, FcFile(&mFile, pFileBlender));
	FcFile_Reader_Init(&mReader, &mFile);
	mVertexTableLength = mTextureTableLength = mNormalTableLength = 0;
	for (; !FcFile_Reader_StringNULL(&mReader); ) {
		if (FcFile_Reader_compEqualString(&mReader, "v ")) {
			x = FcFile_Reader_getFloat(&mReader);
			y = FcFile_Reader_getFloat(&mReader);
			z = FcFile_Reader_getFloat(&mReader);
			mVertexTableLength++;
			FCLIBSSAFECALL(mError, (mVertexTable = (FcVec3f_t*)realloc(mVertexTable, mVertexTableLength * sizeof(FcVec3f_t))), FCFILE_ERROR_OOM);
			mVertexTable[mVertexTableLength - 1] = FcVec3f(x, y, z);
			//printf("v %f %f %f\n", x, y, z);
		}
		else if (FcFile_Reader_compEqualString(&mReader, "vt ")) {
			x = FcFile_Reader_getFloat(&mReader);
			y = FcFile_Reader_getFloat(&mReader);
			mTextureTableLength++;
			FCLIBSSAFECALL(mError, (mTextureTable = (FcVec2f_t*)realloc(mTextureTable, mTextureTableLength * sizeof(FcVec2f_t))), FCFILE_ERROR_OOM);
			mTextureTable[mTextureTableLength - 1] = FcVec2f(x, y);
			//printf("vt %f %f\n", x, y);
		}
		else if (FcFile_Reader_compEqualString(&mReader, "vn ")) {
			x = FcFile_Reader_getFloat(&mReader);
			y = FcFile_Reader_getFloat(&mReader);
			z = FcFile_Reader_getFloat(&mReader);
			mNormalTableLength++;
			FCLIBSSAFECALL(mError, (mNormalTable = (FcVec3f_t*)realloc(mNormalTable, mNormalTableLength * sizeof(FcVec3f_t))), FCFILE_ERROR_OOM);
			mNormalTable[mNormalTableLength - 1] = FcVec3f(x, y, z);
			//printf("vn %f %f %f\n", x, y, z);
		}
		else if (FcFile_Reader_compEqualString(&mReader, "f "))
		{
			FcGame_Object_GetVertices_read(pObject, mVertexTable, mTextureTable, mNormalTable, mVertexTableLength, mTextureTableLength, mNormalTableLength, &mReader);
		}
		else {
			FcFile_Reader_inc(&mReader);
		}
	}
	//FcFile_getFloat();

gError:
	free(mVertexTable);
	free(mTextureTable);
	free(mNormalTable);
	FcFile_Free(&mFile);
	return mError;
}

static FcError_t FcGame_Object_GetVertices_read(FcGame_Object_t* pObject,
	const FcVec3f_t* pPositions,
	const FcVec2f_t* pTextureCoords,
	const FcVec3f_t* pNormals,
	size_t pPositionLength,
	size_t pTextureLength,
	size_t pNormalsLength,
	FcFile_Reader_t* pReader)
{
	FcError_t mError;
	FcVec8f_t mVertex = FcVec8f(0, 0, 0, 0, 0, 0, 0, 0), * mVertexData;
	int32_t x, y, z, l0, l1, mType, i, j, k, mVertexLength;
	i = pObject->mVertexLength;
	mVertexLength = 0;
	mVertexData = NULL;
	mError = FCERROR_NOERROR;
	for (; !FcFile_Reader_compEqualString(pReader, "\n") && !FcFile_Reader_StringNULL(pReader); )
	{
		mType = 0;
		l0 = FcFile_Reader_getOffset(pReader);
		x = FcFile_Reader_getInteger(pReader);
		l1 = FcFile_Reader_getOffset(pReader) - l0;
		mType += l1 ? 1 : 0;

		mType += FcFile_Reader_compEqualString(pReader, "/");
		if (mType == 2) {
			l0 = FcFile_Reader_getOffset(pReader);
			y = FcFile_Reader_getInteger(pReader);
			l1 = FcFile_Reader_getOffset(pReader) - l0;
			mType += l1 ? 1 : 0;
		}

		mType += FcFile_Reader_compEqualString(pReader, "/");
		if (mType == 4) {
			l0 = FcFile_Reader_getOffset(pReader);
			z = FcFile_Reader_getInteger(pReader);
			l1 = FcFile_Reader_getOffset(pReader) - l0;
			mType += l1 ? 1 : 0;
		}

		if (mType == 1 && pPositionLength) {
			mVertex.m[0] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[0] : pPositions[(pPositionLength + x) % pPositionLength].m[0];
			mVertex.m[1] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[1] : pPositions[(pPositionLength + x) % pPositionLength].m[1];
			mVertex.m[2] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[2] : pPositions[(pPositionLength + x) % pPositionLength].m[2];
			mVertex.m[3] = 0;
			mVertex.m[4] = 0;
			mVertex.m[5] = 0;
			mVertex.m[6] = 0;
			mVertex.m[7] = 0;
		}
		else if (mType == 3 && pPositionLength && pTextureLength) {
			mVertex.m[0] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[0] : pPositions[(pPositionLength + x) % pPositionLength].m[0];
			mVertex.m[1] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[1] : pPositions[(pPositionLength + x) % pPositionLength].m[1];
			mVertex.m[2] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[2] : pPositions[(pPositionLength + x) % pPositionLength].m[2];
			mVertex.m[3] = y > 0 ? pTextureCoords[(y - 1) % pTextureLength].m[0] : pTextureCoords[(pTextureLength + y) % pTextureLength].m[0];
			mVertex.m[4] = y > 0 ? pTextureCoords[(y - 1) % pTextureLength].m[1] : pTextureCoords[(pTextureLength + y) % pTextureLength].m[1];
			mVertex.m[5] = 0;
			mVertex.m[6] = 0;
			mVertex.m[7] = 0;
		}
		else if (mType == 4 && pPositionLength && pNormalsLength) {
			mVertex.m[0] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[0] : pPositions[(x + pPositionLength) % pPositionLength].m[0];
			mVertex.m[1] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[1] : pPositions[(x + pPositionLength) % pPositionLength].m[1];
			mVertex.m[2] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[2] : pPositions[(x + pPositionLength) % pPositionLength].m[2];
			mVertex.m[3] = 0;
			mVertex.m[4] = 0;
			mVertex.m[5] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[0] : pNormals[(pNormalsLength + z) % pNormalsLength].m[0];
			mVertex.m[6] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[1] : pNormals[(pNormalsLength + z) % pNormalsLength].m[1];
			mVertex.m[7] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[2] : pNormals[(pNormalsLength + z) % pNormalsLength].m[2];
		}
		else if (mType == 5 && pPositionLength && pTextureLength && pNormalsLength) {
			mVertex.m[0] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[0] : pPositions[(x + pPositionLength) % pPositionLength].m[0];
			mVertex.m[1] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[1] : pPositions[(x + pPositionLength) % pPositionLength].m[1];
			mVertex.m[2] = x > 0 ? pPositions[(x - 1) % pPositionLength].m[2] : pPositions[(x + pPositionLength) % pPositionLength].m[2];
			mVertex.m[3] = y > 0 ? pTextureCoords[(y - 1) % pTextureLength].m[0] : pTextureCoords[(y + pTextureLength) % pTextureLength].m[0];
			mVertex.m[4] = y > 0 ? pTextureCoords[(y - 1) % pTextureLength].m[1] : pTextureCoords[(y + pTextureLength) % pTextureLength].m[1];
			mVertex.m[5] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[0] : pNormals[(z + pNormalsLength) % pNormalsLength].m[0];
			mVertex.m[6] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[1] : pNormals[(z + pNormalsLength) % pNormalsLength].m[1];
			mVertex.m[7] = z > 0 ? pNormals[(z - 1) % pNormalsLength].m[2] : pNormals[(z + pNormalsLength) % pNormalsLength].m[2];
		}
		if (mType) {
			mVertexLength++;
			FCLIBSSAFECALL(mError, (mVertexData = (FcVec8f_t*)realloc(mVertexData, mVertexLength * sizeof(*mVertexData))), FCFILE_ERROR_OOM);
			mVertexData[mVertexLength - 1] = mVertex;
		}
		else
			FcFile_Reader_inc(pReader);
	}

	for (j = 2; j < mVertexLength; j++) {
		FcVec8f_t p[3] = { mVertexData[0], mVertexData[j - 1], mVertexData[j - 0] };
		FcVec3f_t U = FcVec3f_sub(FcVec3f(p[1].m[0], p[1].m[1], p[1].m[2]), FcVec3f(p[0].m[0], p[0].m[1], p[0].m[2]));
		FcVec3f_t V = FcVec3f_sub(FcVec3f(p[2].m[0], p[2].m[1], p[2].m[2]), FcVec3f(p[0].m[0], p[0].m[1], p[0].m[2]));
		FcVec3f_t mNormal = FcVec3f_norm(FcVec3f_cross(U, V));
		for (k = 0; k < 3; k++) {
			mVertex = p[k];
			if (!pNormalsLength) {
				mVertex.m[5] = mNormal.m[0];
				mVertex.m[6] = mNormal.m[1];
				mVertex.m[7] = mNormal.m[2];
			}
			pObject->mVertexLength++;
			FCLIBSSAFECALL(mError, (pObject->mVertexData = (FcVec8f_t*)realloc(pObject->mVertexData, pObject->mVertexLength * sizeof(*pObject->mVertexData))), FCFILE_ERROR_OOM);
			pObject->mVertexData[pObject->mVertexLength - 1] = mVertex;
		}
	}
gError:
	free(mVertexData);
	return mError;
}

FCDEF FcError_t FcGame_Object_free(FcGame_Object_t* pObject) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pObject), FCERROR_INVALID_ARGUMENT);
	free(pObject->mVertexData);
	//free(pObject->mVertexIndices);
	memset(pObject, 0, sizeof(*pObject));
gError:
	return mError;
}

#endif