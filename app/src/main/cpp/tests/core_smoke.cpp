#include "../core/math.hpp"
#include "../scene/ecs.hpp"
#include <cassert>
#include <cmath>
int main(){
 dce::Vec3 v{3,4,0}; assert(std::fabs(v.length()-5.0f)<1e-5f);
 assert(std::fabs(dce::Vec3::dot({1,0,0},{0,1,0}))<1e-5f);
 dce::Registry r; auto id=r.create(); assert(r.alive(id)); r.transform(id).position={1,2,3}; r.tag(id).tag="test"; assert(r.entities().size()==1); assert(r.destroy(id)); assert(!r.alive(id));
 auto projection=dce::Mat4::perspective(1.0f,1.6f,0.1f,100.0f); assert(projection.m[0]!=0&&projection.m[5]!=0);
 auto view=dce::Mat4::lookAt({0,0,3},{0,0,0},{0,1,0}); assert(view.m[14]!=0);
}
