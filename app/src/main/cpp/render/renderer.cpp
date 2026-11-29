#include "renderer.hpp"
#include "shader.hpp"
#include "../core/log.hpp"
#include <GLES3/gl3.h>

namespace dce {
static const char* vertexSrc=R"(#version 300 es
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aColor;
layout(location=2) in vec3 aNormal;
uniform mat4 uMVP;
uniform mat4 uModel;
out vec3 vColor;
out vec3 vNormal;
out vec3 vWorldPos;
void main(){
    vec4 world=uModel*vec4(aPos,1.0);
    vWorldPos=world.xyz;
    vNormal=mat3(uModel)*aNormal;
    vColor=aColor;
    gl_Position=uMVP*vec4(aPos,1.0);
})";

static const char* fragmentSrc=R"(#version 300 es
precision mediump float;
in vec3 vColor;
in vec3 vNormal;
in vec3 vWorldPos;
uniform float uTime;
uniform vec3 uLightDirection;
uniform vec3 uLightColor;
uniform float uAmbient;
out vec4 fragColor;
void main(){
    vec3 n=normalize(vNormal);
    vec3 l=normalize(-uLightDirection);
    float diffuse=max(dot(n,l),0.0);
    float pulse=0.96+0.04*sin(uTime*2.0);
    vec3 illumination=uLightColor*(uAmbient+diffuse*0.85);
    vec3 color=vColor*illumination*pulse;
    fragColor=vec4(color,1.0);
})";

void Renderer::initialize(){
    program_=createProgram(vertexSrc,fragmentSrc);
    if(!program_)return;

    // 24 vertices, split by face so each face has a correct normal.
    const float vertices[]={
        // Front (+Z)
        -1,-1,1, 0.95,0.25,0.60, 0,0,1,  1,-1,1, 0.12,0.90,0.88, 0,0,1,
         1, 1,1, 0.95,0.25,0.60, 0,0,1, -1,1,1, 0.30,0.10,0.90, 0,0,1,
        // Back (-Z)
        -1,-1,-1,0.95,0.25,0.60, 0,0,-1, -1,1,-1,0.30,0.10,0.90,0,0,-1,
         1,1,-1,0.95,0.25,0.60,0,0,-1, 1,-1,-1,0.12,0.90,0.88,0,0,-1,
        // Left (-X)
        -1,-1,-1,0.95,0.25,0.60,-1,0,0, -1,-1,1,0.12,0.90,0.88,-1,0,0,
        -1,1,1,0.30,0.10,0.90,-1,0,0, -1,1,-1,0.95,0.25,0.60,-1,0,0,
        // Right (+X)
        1,-1,-1,0.12,0.90,0.88,1,0,0, 1,1,-1,0.95,0.25,0.60,1,0,0,
        1,1,1,1.0,0.72,0.12,1,0,0, 1,-1,1,0.12,0.90,0.88,1,0,0,
        // Top (+Y)
        -1,1,-1,0.30,0.10,0.90,0,1,0, -1,1,1,0.30,0.10,0.90,0,1,0,
         1,1,1,1.0,0.72,0.12,0,1,0, 1,1,-1,0.95,0.25,0.60,0,1,0,
        // Bottom (-Y)
        -1,-1,-1,0.95,0.25,0.60,0,-1,0, 1,-1,-1,0.12,0.90,0.88,0,-1,0,
         1,-1,1,0.12,0.90,0.88,0,-1,0, -1,-1,1,0.95,0.25,0.60,0,-1,0
    };
    const unsigned short indices[]={
        0,1,2,2,3,0, 4,5,6,6,7,4,
        8,9,10,10,11,8, 12,13,14,14,15,12,
        16,17,18,18,19,16, 20,21,22,22,23,20
    };

    glGenVertexArrays(1,&vao_);
    glBindVertexArray(vao_);
    glGenBuffers(1,&vbo_);
    glBindBuffer(GL_ARRAY_BUFFER,vbo_);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glGenBuffers(1,&ebo_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(indices),indices,GL_STATIC_DRAW);
    const GLsizei stride=9*sizeof(float);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,stride,nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(3*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(6*sizeof(float)));
    glBindVertexArray(0);

    mvpUniform_=glGetUniformLocation(program_,"uMVP");
    modelUniform_=glGetUniformLocation(program_,"uModel");
    timeUniform_=glGetUniformLocation(program_,"uTime");
    lightDirectionUniform_=glGetUniformLocation(program_,"uLightDirection");
    lightColorUniform_=glGetUniformLocation(program_,"uLightColor");
    ambientUniform_=glGetUniformLocation(program_,"uAmbient");
    glEnable(GL_DEPTH_TEST);
    ready_=true;
}
void Renderer::resize(int w,int h){
    width_=w;height_=h;glViewport(0,0,w,h);
    if(h>0)camera_.setAspect(float(w)/float(h));
}
void Renderer::draw(float t){
    glClearColor(0.035f,0.008f,0.055f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    if(!ready_)return;
    Mat4 model=Mat4::rotationY(t*0.65f);
    Mat4 vp=Mat4::multiply(camera_.projection(),camera_.view());
    Mat4 mvp=Mat4::multiply(vp,model);
    glUseProgram(program_);
    glUniformMatrix4fv(mvpUniform_,1,GL_FALSE,mvp.m);
    glUniformMatrix4fv(modelUniform_,1,GL_FALSE,model.m);
    glUniform1f(timeUniform_,t);
    glUniform3f(lightDirectionUniform_,0.35f,-0.8f,-0.45f);
    glUniform3f(lightColorUniform_,1.0f,0.92f,0.82f);
    glUniform1f(ambientUniform_,0.22f);
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_SHORT,nullptr);
    glBindVertexArray(0);
}
}
