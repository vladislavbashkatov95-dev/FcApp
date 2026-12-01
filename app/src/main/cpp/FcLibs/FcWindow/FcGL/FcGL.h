//
// Created by human on 21.02.23.
//

#ifndef __FCGL_H__
#define __FCGL_H__

#include "../FcPlatform/FcPlatform.h"
#include "include/FcGL_Context.h"
#include "FcGL_Program/FcGL_Program.h"
#include "FcGL_Buffer/FcGL_Buffer.h"
#include "FcGL_Buffer/FcGL_Buffer_Array.h"
#include "FcGL_Texture/FcGL_Texture.h"

#ifndef APIENTRY
#define APIENTRY
#endif

static void APIENTRY glCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam);

#include "src/FcGL_Definition.h"

#endif //__FCGL_H__
