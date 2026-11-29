#include "renderer.hpp"
#include "shader.hpp"
#include <GLES3/gl3.h>
namespace dce {
static const char* vertexSrc=R"(#version 300 es
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aColor;
uniform mat4 uMVP;
out vec3 vColor;
void main(){vColor=aColor;gl_Position=uMVP*vec4(aPos,1.0);})";
static const char* fragmentSrc=R"(#version 300 es
precision mediump float;
in vec3 vColor;
uniform float uTime;
out vec4 fragColor;
void main(){float pulse=0.92+0.08*sin(uTime*2.3);fragColor=vec4(vColor*pulse,1.0);})";
void Renderer::initialize(){
 program_=createProgram(vertexSrc,fragmentSrc);if(!program_)return;
 // Cube vertices: xyz position followed by rgb. Six faces, indexed triangles.
 const float v[]={
 -1,-1,-1, 1,0.18,0.62,  1,-1,-1, 0.12,0.9,0.88,  1,1,-1, 0.95,0.25,0.6, -1,1,-1, 0.3,0.1,0.9,
 -1,-1, 1, 0.95,0.25,0.6,  1,-1, 1, 0.12,0.9,0.88,  1,1,1, 1,0.72,0.12, -1,1,1, 0.3,0.1,0.9};
 const unsigned short idx[]={0,1,2,2,3,0, 4,6,5,6,4,7, 0,4,5,5,1,0, 3,2,6,6,7,3, 1,5,6,6,2,1, 0,3,7,7,4,0};
 glGenVertexArrays(1,&vao_);glBindVertexArray(vao_);
 glGenBuffers(1,&vbo_);glBindBuffer(GL_ARRAY_BUFFER,vbo_);glBufferData(GL_ARRAY_BUFFER,sizeof(v),v,GL_STATIC_DRAW);
 glGenBuffers(1,&ebo_);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo_);glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(idx),idx,GL_STATIC_DRAW);
 glEnableVertexAttribArray(0);glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,6*sizeof(float),nullptr);
 glEnableVertexAttribArray(1);glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,6*sizeof(float),reinterpret_cast<void*>(3*sizeof(float)));
 glBindVertexArray(0);mvpUniform_=glGetUniformLocation(program_,"uMVP");glEnable(GL_DEPTH_TEST);ready_=true;
}
void Renderer::resize(int w,int h){width_=w;height_=h;glViewport(0,0,w,h);if(h>0)projection_=Mat4::perspective(1.04719755f,float(w)/float(h),0.1f,100.0f);}
void Renderer::draw(float t){
 glClearColor(0.035f,0.008f,0.055f,1.0f);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);if(!ready_)return;
 Mat4 model=Mat4::multiply(Mat4::rotationY(t*0.65f),Mat4::rotationY(0.1f));
 Mat4 view=Mat4::translation({0,0,-4.2f});Mat4 vp=Mat4::multiply(projection_,view);Mat4 mvp=Mat4::multiply(vp,model);
 glUseProgram(program_);glUniformMatrix4fv(mvpUniform_,1,GL_FALSE,mvp.m);glUniform1f(glGetUniformLocation(program_,"uTime"),t);
 glBindVertexArray(vao_);glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_SHORT,nullptr);glBindVertexArray(0);
}
}
