#pragma once
#include <cstdint>
#include <vector>
#include "../core/math.hpp"

namespace dce {
struct MeshVertex {
    Vec3 position{};
    Color color{};
    Vec3 normal{};
};
struct MeshData {
    std::vector<MeshVertex> vertices;
    std::vector<std::uint32_t> indices;
    bool valid() const { return !vertices.empty() && !indices.empty(); }
    void clear() { vertices.clear(); indices.clear(); }
};

inline MeshData makeCube(float halfExtent=0.5f, Color color={0.8f,0.8f,0.8f,1.0f}) {
    MeshData mesh;
    if (halfExtent<=0.0f) return mesh;
    const Vec3 p[6][4]={
        {{-halfExtent,-halfExtent, halfExtent},{halfExtent,-halfExtent,halfExtent},{halfExtent,halfExtent,halfExtent},{-halfExtent,halfExtent,halfExtent}},
        {{halfExtent,-halfExtent,-halfExtent},{-halfExtent,-halfExtent,-halfExtent},{-halfExtent,halfExtent,-halfExtent},{halfExtent,halfExtent,-halfExtent}},
        {{-halfExtent,-halfExtent,-halfExtent},{-halfExtent,-halfExtent,halfExtent},{-halfExtent,halfExtent,halfExtent},{-halfExtent,halfExtent,-halfExtent}},
        {{halfExtent,-halfExtent,halfExtent},{halfExtent,-halfExtent,-halfExtent},{halfExtent,halfExtent,-halfExtent},{halfExtent,halfExtent,halfExtent}},
        {{-halfExtent,halfExtent,halfExtent},{halfExtent,halfExtent,halfExtent},{halfExtent,halfExtent,-halfExtent},{-halfExtent,halfExtent,-halfExtent}},
        {{-halfExtent,-halfExtent,-halfExtent},{halfExtent,-halfExtent,-halfExtent},{halfExtent,-halfExtent,halfExtent},{-halfExtent,-halfExtent,halfExtent}}
    };
    const Vec3 normals[6]={{0,0,1},{0,0,-1},{-1,0,0},{1,0,0},{0,1,0},{0,-1,0}};
    for(std::uint32_t face=0;face<6;++face){
        const std::uint32_t base=face*4;
        for(int i=0;i<4;++i) mesh.vertices.push_back({p[face][i],color,normals[face]});
        mesh.indices.insert(mesh.indices.end(),{base,base+1,base+2,base+2,base+3,base});
    }
    return mesh;
}
inline MeshData makePlane(float halfExtent=0.5f, Color color={0.7f,0.7f,0.7f,1.0f}) {
    MeshData mesh;
    if(halfExtent<=0.0f) return mesh;
    mesh.vertices={
        {{-halfExtent,0,-halfExtent},color,{0,1,0}},
        {{ halfExtent,0,-halfExtent},color,{0,1,0}},
        {{ halfExtent,0, halfExtent},color,{0,1,0}},
        {{-halfExtent,0, halfExtent},color,{0,1,0}}
    };
    mesh.indices={0,2,1,0,3,2};
    return mesh;
}
}
