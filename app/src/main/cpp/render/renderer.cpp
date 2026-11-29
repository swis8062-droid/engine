#include "renderer.hpp"
#include "shader.hpp"
#include <GLES3/gl3.h>
namespace dce {
static const char* vertexSrc=R"(#version 300 es
layout(location=0) in vec2 aPos;
uniform float uTime;
void main(){
 float a=uTime*0.35;
 mat2 r=mat2(cos(a),-sin(a),sin(a),cos(a));
 vec2 p=r*aPos;
 gl_Position=vec4(p,0.0,1.0);
})";
static const char* fragmentSrc=R"(#version 300 es
precision mediump float;
uniform float uTime;
out vec4 fragColor;
void main(){
 float pulse=0.5+0.5*sin(uTime*2.0);
 vec3 c=mix(vec3(0.12,0.92,0.88),vec3(1.0,0.20,0.62),pulse);
 fragColor=vec4(c,1.0);
})";
void Renderer::initialize(){
 program_=createProgram(vertexSrc,fragmentSrc);
 if(!program_) return;
 const float vertices[]={0.0f,0.72f,-0.62f,-0.48f,0.62f,-0.48f};
 glGenVertexArrays(1,&vao_); glBindVertexArray(vao_);
 glGenBuffers(1,&vbo_); glBindBuffer(GL_ARRAY_BUFFER,vbo_);
 glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
 glEnableVertexAttribArray(0); glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),nullptr);
 glBindVertexArray(0); glEnable(GL_DEPTH_TEST); ready_=true;
}
void Renderer::resize(int width,int height){width_=width;height_=height;glViewport(0,0,width_,height_);}
void Renderer::draw(float timeSeconds){
 glClearColor(0.035f,0.008f,0.055f,1.0f); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 if(!ready_)return;
 glUseProgram(program_); glUniform1f(glGetUniformLocation(program_,"uTime"),timeSeconds);
 glBindVertexArray(vao_); glDrawArrays(GL_TRIANGLES,0,3); glBindVertexArray(0);
}
}
