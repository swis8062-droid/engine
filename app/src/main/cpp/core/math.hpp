#pragma once
#include <cmath>
namespace dce {
struct Vec3 {
 float x{0},y{0},z{0};
 Vec3 operator+(const Vec3& r)const{return{x+r.x,y+r.y,z+r.z};}
 Vec3 operator-(const Vec3& r)const{return{x-r.x,y-r.y,z-r.z};}
 Vec3 operator*(float s)const{return{x*s,y*s,z*s};}
 float length()const{return std::sqrt(x*x+y*y+z*z);}
 Vec3 normalized()const{float n=length();return n>1e-6f?(*this)*(1.0f/n):Vec3{};}
 static float dot(const Vec3&a,const Vec3&b){return a.x*b.x+a.y*b.y+a.z*b.z;}
 static Vec3 cross(const Vec3&a,const Vec3&b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
};
struct Color {float r{1},g{1},b{1},a{1};};
struct Mat4 {
 float m[16]{};
 static Mat4 identity(){Mat4 r{};r.m[0]=r.m[5]=r.m[10]=r.m[15]=1;return r;}
 static Mat4 perspective(float fovYRadians,float aspect,float nearZ,float farZ){
  Mat4 r{};if(aspect<=0||nearZ<=0||farZ<=nearZ)return r;
  float f=1.0f/std::tan(fovYRadians*0.5f);r.m[0]=f/aspect;r.m[5]=f;r.m[10]=(farZ+nearZ)/(nearZ-farZ);r.m[11]=-1;r.m[14]=(2*farZ*nearZ)/(nearZ-farZ);return r;
 }
 static Mat4 rotationY(float a){Mat4 r=identity();r.m[0]=std::cos(a);r.m[2]=-std::sin(a);r.m[8]=std::sin(a);r.m[10]=std::cos(a);return r;}
 static Mat4 translation(Vec3 v){Mat4 r=identity();r.m[12]=v.x;r.m[13]=v.y;r.m[14]=v.z;return r;}
 static Mat4 scale(Vec3 v){Mat4 r{};r.m[0]=v.x;r.m[5]=v.y;r.m[10]=v.z;r.m[15]=1;return r;}
 static Mat4 rotationX(float a){Mat4 r=identity();r.m[5]=std::cos(a);r.m[6]=std::sin(a);r.m[9]=-std::sin(a);r.m[10]=std::cos(a);return r;}
 static Mat4 rotationZ(float a){Mat4 r=identity();r.m[0]=std::cos(a);r.m[1]=std::sin(a);r.m[4]=-std::sin(a);r.m[5]=std::cos(a);return r;}
 static Mat4 multiply(const Mat4&a,const Mat4&b){Mat4 r{};for(int c=0;c<4;++c)for(int row=0;row<4;++row)for(int k=0;k<4;++k)r.m[c*4+row]+=a.m[k*4+row]*b.m[c*4+k];return r;}
 static Mat4 lookAt(Vec3 eye,Vec3 center,Vec3 up){
  Vec3 f=(center-eye).normalized(),s=Vec3::cross(f,up).normalized(),u=Vec3::cross(s,f);
  Mat4 r=identity();r.m[0]=s.x;r.m[4]=s.y;r.m[8]=s.z;r.m[1]=u.x;r.m[5]=u.y;r.m[9]=u.z;r.m[2]=-f.x;r.m[6]=-f.y;r.m[10]=-f.z;
  r.m[12]=-Vec3::dot(s,eye);r.m[13]=-Vec3::dot(u,eye);r.m[14]=Vec3::dot(f,eye);return r;
 }
};
}
