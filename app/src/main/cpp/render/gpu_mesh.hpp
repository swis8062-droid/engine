#pragma once
#include <GLES3/gl3.h>
#include <cstddef>
#include "mesh.hpp"

namespace dce {
// Small OpenGL ES mesh owner. Call release while a valid EGL context is current.
class GpuMesh {
public:
    GpuMesh()=default;
    ~GpuMesh(){ /* Explicit release is required before EGL context teardown. */ }
    GpuMesh(const GpuMesh&)=delete;
    GpuMesh& operator=(const GpuMesh&)=delete;

    bool upload(const MeshData& data) {
        if(!data.valid() || data.indices.size()>static_cast<std::size_t>(0x7fffffff)) return false;
        release();
        glGenVertexArrays(1,&vao_);
        glGenBuffers(1,&vbo_);
        glGenBuffers(1,&ebo_);
        if(!vao_||!vbo_||!ebo_){release();return false;}
        glBindVertexArray(vao_);
        glBindBuffer(GL_ARRAY_BUFFER,vbo_);
        glBufferData(GL_ARRAY_BUFFER,data.vertices.size()*sizeof(MeshVertex),data.vertices.data(),GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,ebo_);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,data.indices.size()*sizeof(std::uint32_t),data.indices.data(),GL_STATIC_DRAW);
        const GLsizei stride=sizeof(MeshVertex);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(offsetof(MeshVertex,position)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(offsetof(MeshVertex,color)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE,stride,reinterpret_cast<void*>(offsetof(MeshVertex,normal)));
        glBindVertexArray(0);
        indexCount_=static_cast<GLsizei>(data.indices.size());
        return true;
    }

    void draw() const {
        if(!vao_||indexCount_<=0)return;
        glBindVertexArray(vao_);
        glDrawElements(GL_TRIANGLES,indexCount_,GL_UNSIGNED_INT,nullptr);
        glBindVertexArray(0);
    }

    void release() {
        if(ebo_)glDeleteBuffers(1,&ebo_);
        if(vbo_)glDeleteBuffers(1,&vbo_);
        if(vao_)glDeleteVertexArrays(1,&vao_);
        vao_=vbo_=ebo_=0;
        indexCount_=0;
    }

    bool ready() const {return vao_!=0&&indexCount_>0;}
    GLsizei indexCount() const {return indexCount_;}

private:
    GLuint vao_{0},vbo_{0},ebo_{0};
    GLsizei indexCount_{0};
};
}
