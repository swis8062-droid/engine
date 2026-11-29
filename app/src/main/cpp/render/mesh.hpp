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
inline MeshData makeSphere(float radius=0.5f, std::uint32_t rings=12, std::uint32_t sectors=16, Color color={0.8f,0.8f,0.8f,1.0f}) {
    MeshData mesh;
    if(radius<=0.0f || rings<2 || sectors<3) return mesh;
    for(std::uint32_t r=0;r<=rings;++r){
        const float v=static_cast<float>(r)/static_cast<float>(rings);
        const float phi=v*3.14159265358979323846f;
        for(std::uint32_t s=0;s<=sectors;++s){
            const float u=static_cast<float>(s)/static_cast<float>(sectors);
            const float theta=u*6.28318530717958647692f;
            Vec3 normal{std::sin(phi)*std::cos(theta),std::cos(phi),std::sin(phi)*std::sin(theta)};
            mesh.vertices.push_back({normal*radius,color,normal});
        }
    }
    for(std::uint32_t r=0;r<rings;++r){
        for(std::uint32_t s=0;s<sectors;++s){
            const std::uint32_t a=r*(sectors+1)+s;
            const std::uint32_t b=a+sectors+1;
            mesh.indices.insert(mesh.indices.end(),{a,b,a+1,a+1,b,b+1});
        }
    }
    return mesh;
}
inline MeshData makeCylinder(float radius=0.5f, float height=1.0f, std::uint32_t segments=16, Color color={0.8f,0.8f,0.8f,1.0f}) {
    MeshData mesh;
    if(radius<=0.0f||height<=0.0f||segments<3)return mesh;
    const float half=height*0.5f;
    for(std::uint32_t i=0;i<=segments;++i){
        const float a=static_cast<float>(i)*6.28318530717958647692f/static_cast<float>(segments);
        Vec3 n{std::cos(a),0,std::sin(a)};
        mesh.vertices.push_back({{radius*n.x,-half,radius*n.z},color,n});
        mesh.vertices.push_back({{radius*n.x, half,radius*n.z},color,n});
    }
    for(std::uint32_t i=0;i<segments;++i){
        std::uint32_t b=i*2;
        mesh.indices.insert(mesh.indices.end(),{b,b+1,b+2,b+2,b+1,b+3});
    }
    // Flat caps
    std::uint32_t bottom=static_cast<std::uint32_t>(mesh.vertices.size());
    mesh.vertices.push_back({{0,-half,0},color,{0,-1,0}});
    std::uint32_t top=static_cast<std::uint32_t>(mesh.vertices.size());
    mesh.vertices.push_back({{0,half,0},color,{0,1,0}});
    for(std::uint32_t i=0;i<segments;++i){
        std::uint32_t a=i*2,b=((i+1)%segments)*2;
        mesh.indices.insert(mesh.indices.end(),{bottom,b,a,top,a+1,b+1});
    }
    return mesh;
}
inline MeshData makeCone(float radius=0.5f, float height=1.0f, std::uint32_t segments=16, Color color={0.8f,0.8f,0.8f,1.0f}) {
    MeshData mesh;
    if(radius<=0.0f||height<=0.0f||segments<3)return mesh;
    const float half=height*0.5f;
    for(std::uint32_t i=0;i<=segments;++i){
        float a=static_cast<float>(i)*6.28318530717958647692f/static_cast<float>(segments);
        Vec3 n{std::cos(a),radius/height,std::sin(a)};
        n=n.normalized();
        mesh.vertices.push_back({{radius*std::cos(a),-half,radius*std::sin(a)},color,n});
    }
    const std::uint32_t tip=static_cast<std::uint32_t>(mesh.vertices.size());
    mesh.vertices.push_back({{0,half,0},color,{0,1,0}});
    for(std::uint32_t i=0;i<segments;++i)mesh.indices.insert(mesh.indices.end(),{i,i+1,tip});
    const std::uint32_t base=static_cast<std::uint32_t>(mesh.vertices.size());
    mesh.vertices.push_back({{0,-half,0},color,{0,-1,0}});
    for(std::uint32_t i=0;i<segments;++i){
        float a=static_cast<float>(i)*6.28318530717958647692f/static_cast<float>(segments);
        mesh.vertices.push_back({{radius*std::cos(a),-half,radius*std::sin(a)},color,{0,-1,0}});
    }
    for(std::uint32_t i=0;i<segments;++i)mesh.indices.insert(mesh.indices.end(),{base,base+1+i,base+1+((i+1)%segments)});
    return mesh;
}
inline bool validateMesh(const MeshData& mesh) {
    if(mesh.vertices.empty()||mesh.indices.empty()||mesh.indices.size()%3!=0)return false;
    for(auto i:mesh.indices)if(i>=mesh.vertices.size())return false;
    for(const auto& v:mesh.vertices)if(!std::isfinite(v.position.x)||!std::isfinite(v.position.y)||!std::isfinite(v.position.z)||!std::isfinite(v.normal.x)||!std::isfinite(v.normal.y)||!std::isfinite(v.normal.z))return false;
    return true;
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
