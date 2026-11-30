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
uniform vec3 uTint;
out vec4 fragColor;
void main(){
    vec3 n=normalize(vNormal);
    vec3 l=normalize(-uLightDirection);
    float diffuse=max(dot(n,l),0.0);
    float pulse=0.96+0.04*sin(uTime*2.0);
    vec3 illumination=uLightColor*(uAmbient+diffuse*0.85);
    vec3 color=vColor*uTint*illumination*pulse;
    fragColor=vec4(color,1.0);
})";

void Renderer::initialize(){
    ui_.initialize();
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
    tintUniform_=glGetUniformLocation(program_,"uTint");
    glEnable(GL_DEPTH_TEST);
    ready_=true;
}
void Renderer::resize(int w,int h){
    width_=w;height_=h;glViewport(0,0,w,h);ui_.resize(w,h);
    if(h>0)camera_.setAspect(float(w)/float(h));
}
void Renderer::draw(float t){
    glClearColor(0.38f,0.68f,0.92f,1.0f); // sky blue editor background
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    if(!ready_)return;
    const Mat4 vp=Mat4::multiply(camera_.projection(),camera_.view());
    glUseProgram(program_);
    glUniform1f(timeUniform_,t);
    glUniform3f(lightDirectionUniform_,0.35f,-0.8f,-0.45f);
    glUniform3f(lightColorUniform_,1.0f,0.92f,0.82f);
    glUniform1f(ambientUniform_,0.24f);
    glBindVertexArray(vao_);
    auto drawCube=[&](Vec3 position,Vec3 scale,Vec3 tint,float rotationY,float rotationX=0.0f){
        Mat4 model=Mat4::multiply(Mat4::translation(position),
            Mat4::multiply(Mat4::rotationY(rotationY),
                Mat4::multiply(Mat4::rotationX(rotationX),Mat4::scale(scale))));
        Mat4 mvp=Mat4::multiply(vp,model);
        glUniformMatrix4fv(mvpUniform_,1,GL_FALSE,mvp.m);
        glUniformMatrix4fv(modelUniform_,1,GL_FALSE,model.m);
        glUniform3f(tintUniform_,tint.x,tint.y,tint.z);
        glDrawElements(GL_TRIANGLES,36,GL_UNSIGNED_SHORT,nullptr);
    };
    drawCube({0,-1.25f,0},{3.5f,0.12f,3.5f},{0.22f,0.30f,0.48f},0);
    for(int i=-5;i<=5;++i){
        float p=float(i)*0.58f;
        drawCube({p,-1.10f,0},{0.012f,0.008f,3.1f},{0.12f,0.70f,0.82f},0);
        drawCube({0,-1.10f,p},{3.1f,0.008f,0.012f},{0.62f,0.15f,0.75f},0);
    }
    drawCube({0,0.05f,0},{0.58f,0.58f,0.58f},{1.0f,0.72f,0.18f},t*0.72f,t*0.25f);
    drawCube({-1.25f,-0.05f,0.15f},{0.38f,0.38f,0.38f},{0.12f,0.85f,0.92f},-t*0.9f);
    drawCube({1.25f,0.10f,0.15f},{0.42f,0.42f,0.42f},{0.95f,0.22f,0.56f},t*1.1f);
    drawCube({0,0.95f,0},{0.24f,0.24f,0.24f},{0.32f,0.42f,1.0f},-t*1.4f,t*0.6f);
    drawCube({-0.45f,0.72f,-1.15f},{0.18f,0.52f,0.18f},{0.20f,0.95f,0.55f},t*0.4f);
    drawCube({0.45f,0.72f,-1.15f},{0.18f,0.52f,0.18f},{0.20f,0.95f,0.55f},-t*0.4f);
    drawCube({-2.1f,-0.35f,-1.5f},{0.22f,0.85f,0.22f},{0.78f,0.24f,0.95f},t*0.2f);
    drawCube({2.1f,-0.35f,-1.5f},{0.22f,0.85f,0.22f},{0.78f,0.24f,0.95f},-t*0.2f);
    drawCube({0,-0.65f,1.75f},{0.85f,0.16f,0.30f},{0.15f,0.50f,1.0f},t*0.3f);
    // Stylized animated humanoid characters (cube-based, no external assets).
    auto drawCharacter=[&](float x,float z,float phase,Vec3 bodyColor,Vec3 headColor){
        float walk=std::sin(t*4.2f+phase)*0.32f;
        float bob=std::fabs(std::sin(t*4.2f+phase))*0.07f;
        drawCube({x,0.12f+bob,z},{0.30f,0.43f,0.20f},bodyColor,0.0f);
        drawCube({x,0.72f+bob,z},{0.25f,0.25f,0.23f},headColor,0.0f);
        // eye pair
        drawCube({x-0.09f,0.75f+bob,z+0.205f},{0.045f,0.055f,0.025f},{0.04f,0.04f,0.08f},0);
        drawCube({x+0.09f,0.75f+bob,z+0.205f},{0.045f,0.055f,0.025f},{0.04f,0.04f,0.08f},0);
        drawCube({x-0.39f,0.12f+bob,z},{0.12f,0.36f,0.12f},bodyColor,walk);
        drawCube({x+0.39f,0.12f+bob,z},{0.12f,0.36f,0.12f},bodyColor,-walk);
        drawCube({x-0.14f,-0.43f+bob,z},{0.13f,0.34f,0.13f},bodyColor,walk);
        drawCube({x+0.14f,-0.43f+bob,z},{0.13f,0.34f,0.13f},bodyColor,-walk);
        drawCube({x-0.14f,-0.76f+bob,z+0.06f},{0.18f,0.10f,0.20f},headColor,walk);
        drawCube({x+0.14f,-0.76f+bob,z+0.06f},{0.18f,0.10f,0.20f},headColor,-walk);
    };
    drawCharacter(-1.55f,-0.35f,t*0.7f,{0.18f,0.75f,0.95f},{0.95f,0.72f,0.20f});
    drawCharacter(1.55f,-0.35f,t*0.7f+2.2f,{0.92f,0.25f,0.65f},{0.28f,0.88f,0.55f});
    // Floating cloud-like props and distant pillars to give the scene depth.
    drawCube({-2.8f,2.6f,-3.4f},{0.70f,0.18f,0.22f},{0.92f,0.96f,1.0f},0);
    drawCube({-2.3f,2.65f,-3.4f},{0.50f,0.20f,0.25f},{0.96f,0.98f,1.0f},0);
    drawCube({2.8f,2.7f,-3.5f},{0.80f,0.18f,0.25f},{0.96f,0.98f,1.0f},0);

    glBindVertexArray(0);
    ui_.draw();
}
}
