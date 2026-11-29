#pragma once
#include <GLES3/gl3.h>
namespace dce {
GLuint compileShader(GLenum type,const char* source);
GLuint createProgram(const char* vertex,const char* fragment);
}
