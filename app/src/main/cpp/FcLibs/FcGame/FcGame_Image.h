#ifndef __FCGAME_IMAGE_H__
#define __FCGAME_IMAGE_H__

typedef struct FcGame_Image_t {
	GLuint mWidth;
	GLuint mHeight;
	uint32_t mMax;
	uint32_t mMin;
	uint32_t mImage[1];
}FcGame_Image_t;

FCDEF FcError_t FcGame_Image_rand(FcGame_Image_t** pPlane, GLuint xWidth, GLuint yHeight, GLuint mSeed);
FCDEF FcError_t FcGame_Image_rand_free(FcGame_Image_t** pPlane);

FCDEF FcError_t FcGame_Image_rand(FcGame_Image_t** pPlane, GLuint xWidth, GLuint yHeight, GLuint mSeed) {
	size_t mMemorySize, x, y, i, j;
	uint32_t(*mImage), mMin, mMax;
	FcError_t mError = FCERROR_NOERROR;
	size_t mCenter[2] = { xWidth / 2, yHeight / 2 };
	uint8_t mMatrixDirection[3][3];
	FCLIBSSAFECALL(mError, pPlane, FCUI_ERROR_PARAMETERS);

	mMemorySize = (xWidth * yHeight) * sizeof((*pPlane)->mImage[0]);

	*pPlane = (FcGame_Image_t*)malloc(mMemorySize + sizeof(FcGame_Image_t));
	FCUISAFECALL(mError, *pPlane, FCERROR_MALLOC_OOM);

	mImage = (*pPlane)->mImage;

	for (i = 0; i < 3; i++) 
		for (j = 0; j < 3; j++)
			mMatrixDirection[i][j] = 0;
	
	for (y = 0; y < yHeight; y++) {
		for (x = 0; x < xWidth; x++) {
			mImage[y * xWidth + x] = 0;
			mMin = min(mMin, mImage[y * xWidth + x]);
			mMax = max(mMax, mImage[y * xWidth + x]);
		}
	}
	srand(mSeed);
	while (mCenter[0] >= 0 && mCenter[0] < xWidth &&
		mCenter[1] >= 0 && mCenter[1] < yHeight) {
		x = 3 * rand() / RAND_MAX;
		y = 3 * rand() / RAND_MAX;
		mImage[mCenter[1] * xWidth + mCenter[0]] = UINT_MAX;
		mMatrixDirection[y][x] += 1;
		if (mMatrixDirection[y][x] > 9) {
			mCenter[1] += 1 - y;
			mCenter[0] += 1 - x;
			mMatrixDirection[y][x] = 0;
 		}
	}

	(*pPlane)->mMax = mMax;
	(*pPlane)->mMin = mMin;

gError:
	return mError;
}

FCDEF FcError_t FcGame_Image_rand_free(FcGame_Image_t** pPlane) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, pPlane, FCUI_ERROR_PARAMETERS);
	free(*pPlane);
	memset(*pPlane, 0, sizeof(**pPlane));
gError:
	return mError;
}

#endif //__FCGAME_IMAGE_H__