#ifndef __FCGAME_MESH_H__
#define __FCGAME_MESH_H__

#include <malloc.h>

typedef struct FcGame_Mesh_t {
	float mWidthX;
	float mWidthY;
	GLuint mLength;
	size_t mSize;
	size_t mDrawMode;
	const FcPlatform_GL_t* pPlatform_GL;
	FcGL_Buffer_Array_v3_t	mBuffer;
	FcVec8f_t				mData[1];
}FcGame_Mesh_t;

typedef enum {
	FCGAME_PLANE_XZ,
	FCGAME_PLANE_XY,
	FCGAME_PLANE_YZ
} FcGame_PlaneAxis_t;

FCDEF double FcGame_PerlinNoise(double x, double y, double gain, int octaves, int hgrid, int seed);
FCDEF FcError_t FcGame_Mesh_plane(FcGame_Mesh_t** pMesh, ptrdiff_t xWidth, ptrdiff_t yWidth, float stepX, float stepZ);
FCDEF FcError_t FcGame_Mesh_cube(FcGame_Mesh_t** pMesh, float size);
FCDEF FcError_t FcGame_Mesh_sphere(FcGame_Mesh_t** pMesh, float radius, ptrdiff_t stackCount, ptrdiff_t sectorCount);
FCDEF FcError_t FcGame_Mesh_recalculateNormals(FcGame_Mesh_t* mesh, ptrdiff_t xSegments, ptrdiff_t ySegments);

FCDEF FcError_t FcGame_Mesh_GL(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, FcGame_Mesh_t** pMesh);
FCDEF FcError_t FcGame_Mesh_GL_free(FcWindow_t* pWindow, void* pMesh);
FCDEF FcError_t FcGame_Mesh_GL_free_pM(FcGame_Mesh_t** pMesh);
FCDEF void      FcGame_Mesh_free(FcWindow_t* pWindow, FcGame_Mesh_t** pMesh);
FCDEF void		FcGame_Mesh_draw_GL(FcGame_Mesh_t** pMesh);

FCDEF FcError_t FcGame_Mesh_plane(FcGame_Mesh_t** pMesh, const ptrdiff_t xLength, const ptrdiff_t zLength, const float stepX, const float stepZ) {
	size_t i, j;
	FcVec8f_t* mDataPtr, mData0, mData1;
	FcVec3f_t mNormal, U, V;
	ptrdiff_t x, z, xEnd, xAdd;
	float a0, a1, b0, b1, b2, c0, c1, u0, v0, u1, v1;

	size_t mVertexCount = 2 * (zLength) * (xLength + 1);
	size_t mMemorySize = mVertexCount * sizeof(FcVec8f_t);
	FcError_t mError = FCERROR_NOERROR;
	FCUISAFECALL(mError, pMesh, FCERROR_INVALID_ARGUMENT);
	*pMesh = (FcGame_Mesh_t*)FcMemory(mMemorySize + sizeof(FcGame_Mesh_t), 64);
	FCUISAFECALL(mError, *pMesh, FCERROR_MALLOC_OOM);
	mDataPtr = (*pMesh)->mData;
	for (i = j = 0, z = 0; z < zLength; z++, j++) {
		if ((j & 1) == 0) {
			x = 0;
			xEnd = xLength + 1;
			xAdd = 1;
		}
		else {
			x = xLength;
			xEnd = -1;
			xAdd = -1;
		}
		for (; x != xEnd; x += xAdd, i += 2) {
			a0 = (x + 0) * stepX;
			a1 = (x + 1) * stepX;
			c0 = (z + 0) * stepZ;
			c1 = (z + 1) * stepZ;
			u0 = (float)(x + 0) / xLength;
			u1 = (float)(x + 1) / xLength;
			v0 = (float)(z + 0) / zLength;
			v1 = (float)(z + 1) / zLength;

			b0 = 0;
			b1 = 0;
			b2 = 0;

			U = FcVec3f_sub(FcVec3f(a0, b1, c1), FcVec3f(a0, b0, c0));
			V = FcVec3f_sub(FcVec3f(a1, b2, c0), FcVec3f(a0, b0, c0));
			mNormal = FcVec3f_norm(FcVec3f_cross(U, V));
			mData0 = FcVec8f(a0, b0, c0, u0, v0, mNormal.m[0], mNormal.m[1], mNormal.m[2]);
			mData1 = FcVec8f(a0, b1, c1, u0, v1, mNormal.m[0], mNormal.m[1], mNormal.m[2]);
			mDataPtr[i + 0] = mData0;
			mDataPtr[i + 1] = mData1;
		}
	}
	//if (mVertexCount != i)
	//	i = i;
	(*pMesh)->mWidthY = zLength;
	(*pMesh)->mWidthX = xLength;
	(*pMesh)->mSize = mMemorySize;
	(*pMesh)->mLength = mVertexCount;
	(*pMesh)->mDrawMode = GL_TRIANGLE_STRIP;
	return mError;
gError:
	return mError;
}

FCDEF FcError_t FcGame_Mesh_recalculateNormals(
	FcGame_Mesh_t* mesh,
	ptrdiff_t xSegments,
	ptrdiff_t ySegments
) {
	size_t i, idx00, idx10, idx01, idx11;
	FcError_t mError;
	ptrdiff_t widthX, widthY, z, x;
	size_t vertexCount;
	FcVec8f_t* v;
	FcVec3f_t p00, p10, p01, p11;
	FcVec3f_t edge1, edge2, normal;
	float nx, ny, nz, len, invLen;

	mError = FCERROR_NOERROR;
	FCLIBSSAFECALLOK(mError, (!mesh || xSegments <= 0 || ySegments <= 0), FCERROR_INVALID_ARGUMENT);

	widthX = xSegments + 1;
	widthY = ySegments + 1;
	vertexCount = widthX * widthY;

	FCLIBSSAFECALLOK(mError, (mesh->mLength < vertexCount), FCERROR_INVALID_ARGUMENT);

	v = mesh->mData;

	for (i = 0; i < vertexCount; ++i) {
		v[i].m[5] = 0.0f;
		v[i].m[6] = 0.0f;
		v[i].m[7] = 0.0f;
	}

	for (z = 0; z < ySegments; ++z) {
		for (x = 0; x < xSegments; ++x) {
			idx00 = (z + 0) * widthX + (x + 0);
			idx10 = (z + 0) * widthX + (x + 1);
			idx01 = (z + 1) * widthX + (x + 0);
			idx11 = (z + 1) * widthX + (x + 1);

			p00 = FcVec3f(v[idx00].m[0], v[idx00].m[1], v[idx00].m[2]);
			p10 = FcVec3f(v[idx10].m[0], v[idx10].m[1], v[idx10].m[2]);
			p01 = FcVec3f(v[idx01].m[0], v[idx01].m[1], v[idx01].m[2]);
			p11 = FcVec3f(v[idx11].m[0], v[idx11].m[1], v[idx11].m[2]);

			edge1 = FcVec3f_sub(p10, p00);
			edge2 = FcVec3f_sub(p01, p00);
			normal = FcVec3f_norm(FcVec3f_cross(edge1, edge2));

			v[idx00].m[5] += normal.m[0]; v[idx00].m[6] += normal.m[1]; v[idx00].m[7] += normal.m[2];
			v[idx10].m[5] += normal.m[0]; v[idx10].m[6] += normal.m[1]; v[idx10].m[7] += normal.m[2];
			v[idx01].m[5] += normal.m[0]; v[idx01].m[6] += normal.m[1]; v[idx01].m[7] += normal.m[2];

			edge1 = FcVec3f_sub(p11, p10);
			edge2 = FcVec3f_sub(p01, p10);
			normal = FcVec3f_norm(FcVec3f_cross(edge1, edge2));

			v[idx10].m[5] += normal.m[0]; v[idx10].m[6] += normal.m[1]; v[idx10].m[7] += normal.m[2];
			v[idx11].m[5] += normal.m[0]; v[idx11].m[6] += normal.m[1]; v[idx11].m[7] += normal.m[2];
			v[idx01].m[5] += normal.m[0]; v[idx01].m[6] += normal.m[1]; v[idx01].m[7] += normal.m[2];
		}
	}

	for (i = 0; i < vertexCount; ++i) {
		nx = v[i].m[5];
		ny = v[i].m[6];
		nz = v[i].m[7];
		len = sqrtf(nx * nx + ny * ny + nz * nz);
		if (len > 1e-6f) {
			invLen = 1.0f / len;
			v[i].m[5] = nx * invLen;
			v[i].m[6] = ny * invLen;
			v[i].m[7] = nz * invLen;
		}
		else {
			v[i].m[5] = 0.0f;
			v[i].m[6] = 1.0f;
			v[i].m[7] = 0.0f;
		}
	}

gError:
	return mError;
}
FCDEF FcError_t FcGame_Mesh_cube(FcGame_Mesh_t** pMesh, float size)
{
	ptrdiff_t mOffset;
	FcVec8f_t* mDataPtr;
	size_t mMemorySize;
	FcError_t mError;

	int face;
	int tri;
	int vert;
	int quadIdx;
	int u_bit;
	int v_bit;
	int axis;
	int u_axis;
	int v_axis;

	GLfloat side;
	GLfloat pos[3];
	GLfloat norm[3];
	GLfloat s;
	GLfloat h;
	GLfloat t;

	static const int quadVtxU[6] = { 0, 1, 1, 1, 0, 0 };
	static const int quadVtxV[6] = { 0, 0, 1, 1, 1, 0 };

	mMemorySize = 36 * sizeof(FcVec8f_t);
	mError = FCERROR_NOERROR;
	h = size * 0.5f;

	FCUISAFECALL(mError, pMesh, FCERROR_INVALID_ARGUMENT);
	*pMesh = (FcGame_Mesh_t*)FcMemory(mMemorySize + sizeof(FcGame_Mesh_t), 64);
	FCUISAFECALL(mError, *pMesh, FCERROR_MALLOC_OOM);
	mDataPtr = (*pMesh)->mData;

	mOffset = 0;

	for (face = 0; face < 6; face++)
	{
		axis = face / 2;
		side = (face % 2 == 0) ? -1.0f : 1.0f;

		u_axis = (axis + 1) % 3;
		v_axis = (axis + 2) % 3;

		for (tri = 0; tri < 2; tri++)
		{
			for (vert = 0; vert < 3; vert++)
			{
				quadIdx = tri * 3 + vert;

				u_bit = quadVtxU[quadIdx];
				v_bit = quadVtxV[quadIdx];

				norm[0] = 0.0f; norm[1] = 0.0f; norm[2] = 0.0f;
				pos[0] = 0.0f;  pos[1] = 0.0f;  pos[2] = 0.0f;

				norm[axis] = side;

				pos[axis] = side * h;
				pos[u_axis] = ((GLfloat)u_bit * 2.0f - 1.0f) * h;
				pos[v_axis] = ((GLfloat)v_bit * 2.0f - 1.0f) * h;

				s = (GLfloat)u_bit;
				t = (GLfloat)v_bit;

				if (side < 0.0f)
				{
					pos[u_axis] = -pos[u_axis];
					s = 1.0f - s;
				}

				mDataPtr[mOffset] = FcVec8f(pos[0], pos[1], pos[2], s, t, norm[0], norm[1], norm[2]);

				mOffset++;
			}
		}
	}

	(*pMesh)->mWidthY = size;
	(*pMesh)->mWidthX = size;
	(*pMesh)->mSize = mMemorySize;
	(*pMesh)->mLength = 36;
	(*pMesh)->mDrawMode = GL_TRIANGLES;

gError:
	return mError;
}
FCDEF FcError_t FcGame_Mesh_sphere(FcGame_Mesh_t** pMesh, float radius, ptrdiff_t iStacks, ptrdiff_t iSlices)
{
	ptrdiff_t mOffset;
	FcVec8f_t* mDataPtr;
	GLfloat x[2];
	GLfloat y[2];
	GLfloat z[2];
	GLfloat srho[2];
	GLfloat crho[2];
	GLfloat drho;
	GLfloat dtheta;
	GLfloat ds;
	GLfloat dt;
	GLfloat t;
	GLfloat s;
	size_t mMemorySize;
	FcError_t mError;
	ptrdiff_t i;
	ptrdiff_t j;
	ptrdiff_t k;
	GLfloat rho;
	GLfloat theta;
	GLfloat stheta;
	GLfloat ctheta;

	drho = (GLfloat)(M_PI / (GLfloat)iStacks);
	dtheta = (GLfloat)((M_PI * 2.0) / (GLfloat)iSlices);
	ds = 1.0f / (GLfloat)iSlices;
	dt = 1.0f / (GLfloat)iStacks;
	t = 1.0f;
	s = 0.0f;
	mMemorySize = 2 * (iSlices * iStacks + iSlices) * sizeof(FcVec8f_t);
	mError = FCERROR_NOERROR;

	FCUISAFECALL(mError, pMesh, FCERROR_INVALID_ARGUMENT);
	*pMesh = (FcGame_Mesh_t*)FcMemory(mMemorySize + sizeof(FcGame_Mesh_t), 64);
	FCUISAFECALL(mError, *pMesh, FCERROR_MALLOC_OOM);
	mDataPtr = (*pMesh)->mData;

	mOffset = 0;
	for (i = 0; i < iStacks; i++)
	{
		rho = (GLfloat)i * drho;

		srho[0] = (GLfloat)(sin((double)rho));
		srho[1] = (GLfloat)(sin((double)(rho + drho)));
		crho[0] = (GLfloat)(cos((double)rho));
		crho[1] = (GLfloat)(cos((double)(rho + drho)));

		s = 0.0f;
		for (j = 0; j <= iSlices; j++, s += ds, mOffset += 2)
		{
			theta = (j == iSlices) ? 0.0f : (GLfloat)j * dtheta;
			stheta = (GLfloat)(-sin((double)theta));
			ctheta = (GLfloat)(cos((double)theta));

			for (k = 0; k < 2; k++) {
				x[k] = stheta * srho[k];
				y[k] = ctheta * srho[k];
				z[k] = crho[k];
				mDataPtr[mOffset + k] = FcVec8f(x[k] * radius, y[k] * radius, z[k] * radius, s, t, x[k], y[k], z[k]);
			}
		}
		t -= dt;
	}
	(*pMesh)->mWidthY = radius + radius;
	(*pMesh)->mWidthX = radius + radius;
	(*pMesh)->mSize = mMemorySize;
	(*pMesh)->mLength = 2 * (iSlices * iStacks + iSlices);
	(*pMesh)->mDrawMode = GL_TRIANGLE_STRIP;
gError:
	return mError;
}

FCDEF FcError_t FcGame_Mesh_GL(const FcPlatform_GL_t* pPlatform_GL, FcGL_Program_t* pProgram, FcGame_Mesh_t** pMesh) {
	FcError_t mError;
	FcGL_Buffer_Array_setting_v3_t mSetting;
	mError = FCERROR_NOERROR;
	FCUISAFECALL(mError, pPlatform_GL, FCERROR_INVALID_ARGUMENT);
	FCUISAFECALL(mError, pProgram, FCERROR_INVALID_ARGUMENT);
	FCUISAFECALL(mError, pMesh, FCERROR_INVALID_ARGUMENT);
	(*pMesh)->pPlatform_GL = pPlatform_GL;
	mSetting.mArrayData = (*pMesh)->mData;
	mSetting.mSizeArray = (*pMesh)->mSize;
	mSetting.mVertexAttrib[0] = "aPosition";
	mSetting.mVertexAttrib[1] = "aTexCoord";
	mSetting.mVertexAttrib[2] = "aNormCoord";
	mSetting.mVertexOffset[0] = 0 * sizeof(GLfloat);
	mSetting.mVertexOffset[1] = 3 * sizeof(GLfloat);
	mSetting.mVertexOffset[2] = 5 * sizeof(GLfloat);
	mSetting.mVertexStride[0] = 8 * sizeof(GLfloat);
	mSetting.mVertexStride[1] = 8 * sizeof(GLfloat);
	mSetting.mVertexStride[2] = 8 * sizeof(GLfloat);
	mSetting.mVertexVectorLength[0] = 3;
	mSetting.mVertexVectorLength[1] = 2;
	mSetting.mVertexVectorLength[2] = 3;
	FcGL_Buffer_Array_v3(pPlatform_GL, pProgram, &(*pMesh)->mBuffer, &mSetting);
	*pMesh = (FcGame_Mesh_t*)FcMemory_realloc(*pMesh, sizeof(**pMesh), 64);
	FCUISAFECALL(mError, *pMesh, FCERROR_MALLOC_OOM);
gError:
	return mError;
}

FCDEF void FcGame_Mesh_draw_GL(FcGame_Mesh_t** pMesh) {
	const FcPlatform_GL_t* pPlatform_GL = (*pMesh)->pPlatform_GL;
	FcGL_Buffer_Array_bind_v3((*pMesh)->pPlatform_GL, &(*pMesh)->mBuffer);
	glDrawArrays((*pMesh)->mDrawMode, 0, (*pMesh)->mLength);
}

FCDEF FcError_t FcGame_Mesh_GL_free(FcWindow_t* pWindow, void* pMesh) {
	FcError_t mError = FCERROR_NOERROR;
	FcGame_Mesh_t** mMesh = (FcGame_Mesh_t**)pMesh;
	FcGL_Buffer_Array_free_v3((*mMesh)->pPlatform_GL, &(*mMesh)->mBuffer);
	FcMemory_free(*mMesh);
	*mMesh = NULL;
	return mError;
}

FCDEF FcError_t FcGame_Mesh_GL_free_pM(FcGame_Mesh_t** pMesh) {
	FcError_t mError = FCERROR_NOERROR;
	FcGame_Mesh_t** mMesh = (FcGame_Mesh_t**)pMesh;

	if (*mMesh) {
		FcGL_Buffer_Array_free_v3((*mMesh)->pPlatform_GL, &(*mMesh)->mBuffer);
		FcMemory_free(*mMesh);
		*mMesh = NULL;
	}
	return mError;
}

FCDEF void      FcGame_Mesh_free(FcWindow_t* pWindow, FcGame_Mesh_t** pMesh) {
	if (pWindow && pMesh) {
		FcWindow_GraphicsQueue_push_GL(pWindow, FcGame_Mesh_GL_free, pMesh);
	}
}

#endif // __FCGAME_MESH_H__