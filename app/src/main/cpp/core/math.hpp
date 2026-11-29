#pragma once
#include <cmath>

namespace dce {
struct Vec3 {
    float x{0}, y{0}, z{0};
    Vec3 operator+(const Vec3& rhs) const { return {x+rhs.x,y+rhs.y,z+rhs.z}; }
    Vec3 operator-(const Vec3& rhs) const { return {x-rhs.x,y-rhs.y,z-rhs.z}; }
    Vec3 operator*(float s) const { return {x*s,y*s,z*s}; }
    float length() const { return std::sqrt(x*x+y*y+z*z); }
};
struct Color {
    float r{1}, g{1}, b{1}, a{1};
};
}
