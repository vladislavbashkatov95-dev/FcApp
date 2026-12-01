#ifndef _FCUI_TYPE_CONFIG_E_H_
#define _FCUI_TYPE_CONFIG_E_H_


typedef enum _FcUI_Config_Setting_e {
	FCUI_CONFIG_NONE = 0,
	FCUI_CONFIG_GRAPHICS_GL_0
}FcUI_Config_Setting_e;

typedef struct _FcUI_Config_Setting_t {
	FcUI_Config_Setting_e mTypeConfig;
	void (*pResizeWindow)(unsigned width, unsigned height, void* pWindow, void* mData);
	void* mData;
}FcUI_Graphics_Config_t;

typedef struct _FcUI_View_Vertex_Info_GL0_t {
	float (*mVertex)[4][3][4];
	int (*mIndex)[6];
	size_t mOffsetVertex;
	size_t mOffsetIndex;
	size_t mIndexSet;
}FcUI_View_Vertex_Info_GL0_t;

typedef struct _FcUI_View_Vertex_Array_Info_GL0_t {
	float (*mVertex)[6][3][4];
	size_t mOffsetVertex;
}FcUI_View_Vertex_Array_Info_GL0_t;


typedef struct _FcUI_View_Vertex_Info_u {
	FcUI_View_Vertex_Array_Info_GL0_t	mGLArray0;
	FcUI_View_Vertex_Info_GL0_t			mGL0;
}FcUI_View_Vertex_Info_u;

typedef struct _FcUI_View_Vertex_Info_t {
	FcUI_Config_Setting_e		mType;
	FcUI_View_Vertex_Info_u     mData;
}FcUI_View_Vertex_Info_t;

#endif