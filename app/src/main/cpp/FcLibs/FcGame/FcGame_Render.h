#ifndef _FCGAME_RENDER_H_
#define _FCGAME_RENDER_H_

FCDEF void FcGame_Program_draw(FcGame_Program_t* pProgram, FcGame_Mesh_t* pMesh);





FCDEF void FcGame_Program_draw(FcGame_Program_t* pProgram, FcGame_Mesh_t* pMesh) {
	const FcPlatform_GL_t* pPlatform_GL = pProgram->pPlatform;

	FcGL_Buffer_Array_bind_v3(pProgram->pPlatform, &pMesh->mBuffer);

	glDrawArrays(pMesh->mDrawMode, 0, pMesh->mLength);
	glBindVertexArray(0);
}


#endif //_FCGAME_RENDER_H_