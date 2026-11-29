#include "shader.hpp"
#include "../core/log.hpp"
#include <string>
namespace dce {
GLuint compileShader(GLenum type,const char* source){
 GLuint shader=glCreateShader(type); glShaderSource(shader,1,&source,nullptr); glCompileShader(shader);
 GLint ok=0; glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);
 if(!ok){ GLint len=0; glGetShaderiv(shader,GL_INFO_LOG_LENGTH,&len); std::string logText(static_cast<size_t>(len), '\\0'); glGetShaderInfoLog(shader,len,nullptr,logText.data()); log(LogLevel::Error,"Shader compile failed: "+logText); glDeleteShader(shader); return 0; }
 return shader;
}
GLuint createProgram(const char* vertex,const char* fragment){
 GLuint vs=compileShader(GL_VERTEX_SHADER,vertex), fs=compileShader(GL_FRAGMENT_SHADER,fragment);
 if(!vs||!fs){ if(vs)glDeleteShader(vs); if(fs)glDeleteShader(fs); return 0; }
 GLuint p=glCreateProgram(); glAttachShader(p,vs); glAttachShader(p,fs); glLinkProgram(p);
 GLint ok=0; glGetProgramiv(p,GL_LINK_STATUS,&ok);
 glDeleteShader(vs); glDeleteShader(fs);
 if(!ok){ GLint len=0; glGetProgramiv(p,GL_INFO_LOG_LENGTH,&len); std::string logText(static_cast<size_t>(len),'\\0'); glGetProgramInfoLog(p,len,nullptr,logText.data()); log(LogLevel::Error,"Program link failed: "+logText); glDeleteProgram(p); return 0; }
 return p;
}
}
