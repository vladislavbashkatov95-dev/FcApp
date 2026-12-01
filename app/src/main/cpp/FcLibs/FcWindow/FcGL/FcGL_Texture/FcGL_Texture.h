#ifndef __FCGL_TEXTURE_H__
#define __FCGL_TEXTURE_H__

#include "FcWindow/FcPlatform/FcPlatform_GL.h"


typedef enum FcGL_Texture_Wrap_e{
    FcGL_Texture_WRAP_EDGE = GL_CLAMP_TO_EDGE,
    FcGL_Texture_WRAP_REPEAT = GL_REPEAT,
#ifdef GL_CLAMP_TO_BORDER
    FcGL_Texture_WRAP_BORDER = GL_CLAMP_TO_BORDER,
#endif
    FcGL_Texture_WRAP_MIRRORED_REPEAT = GL_MIRRORED_REPEAT,
#ifdef GL_MIRROR_CLAMP_TO_EDGE
    FcGL_Texture_WRAP_MIRRORED_EDGE = GL_MIRROR_CLAMP_TO_EDGE
#endif
}FcGL_Texture_Wrap_e;

typedef enum FcGL_Texture_Filter_e{
    FcGL_Texture_Filter_LINEAR = GL_LINEAR,
    FcGL_Texture_Filter_NEAREST = GL_NEAREST
}FcGL_Texture_Filter_e;

typedef enum FcGL_Texture_Format_e{
    FcGL_Texture_Format_R = GL_RED,
    FcGL_Texture_Format_RG = GL_RG,
    FcGL_Texture_Format_RGB = GL_RGB,
    FcGL_Texture_Format_RGBA = GL_RGBA,
    FcGL_Texture_Format_DEPTH = GL_DEPTH_COMPONENT,
    FcGL_Texture_Format_DEPTH_STECIL = GL_DEPTH_STENCIL
}FcGL_Texture_Format_e;

#include "FcGL_Texture_2D.h"

#endif //__FCGL_TEXTURE_H__
