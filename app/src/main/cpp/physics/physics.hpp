#pragma once
#include "../scene/ecs.hpp"
#include <algorithm>
namespace dce {
// Basic AABB physics: gravity/integration and axis-aligned overlap resolution.
// Rotational collision is not supported in this lightweight implementation.
class PhysicsSystem {
public:
 Vec3 gravity{0.0f,-9.81f,0.0f};
 void step(Registry& registry,float dt) const {
  if(dt<=0.0f || dt>0.1f) return;
  const auto ids=registry.entities();
  for(EcsId id:ids){
   auto& p=registry.physics(id); auto& t=registry.transform(id);
   if(!p.enabled || p.isStatic) continue;
   if(p.useGravity) p.velocity=p.velocity+gravity*dt;
   p.velocity=p.velocity+p.acceleration*dt;
   t.position=t.position+p.velocity*dt;
  }
  for(std::size_t i=0;i<ids.size();++i) for(std::size_t j=i+1;j<ids.size();++j){
   auto& a=registry.physics(ids[i]); auto& b=registry.physics(ids[j]);
   if(!a.enabled||!b.enabled||(!a.isStatic&&!b.isStatic)) continue;
   auto& ta=registry.transform(ids[i]); auto& tb=registry.transform(ids[j]);
   Vec3 d=tb.position-ta.position;
   Vec3 overlap{a.halfExtents.x+b.halfExtents.x-std::abs(d.x),
                a.halfExtents.y+b.halfExtents.y-std::abs(d.y),
                a.halfExtents.z+b.halfExtents.z-std::abs(d.z)};
   if(overlap.x<=0||overlap.y<=0||overlap.z<=0) continue;
   int axis=overlap.x<overlap.y?(overlap.x<overlap.z?0:2):(overlap.y<overlap.z?1:2);
   float sign=axis==0?(d.x>=0?1.0f:-1.0f):axis==1?(d.y>=0?1.0f:-1.0f):(d.z>=0?1.0f:-1.0f);
   float pen=axis==0?overlap.x:axis==1?overlap.y:overlap.z;
   const bool ad=!a.isStatic,bd=!b.isStatic;
   float shareA=ad?(bd?0.5f:1.0f):0.0f,shareB=bd?(ad?0.5f:1.0f):0.0f;
   Vec3 correction{}; if(axis==0)correction.x=sign*pen; if(axis==1)correction.y=sign*pen;if(axis==2)correction.z=sign*pen;
   ta.position=ta.position-correction*shareA;tb.position=tb.position+correction*shareB;
   if(axis==0){if(ad)a.velocity.x=0;if(bd)b.velocity.x=0;}
   if(axis==1){if(ad)a.velocity.y=0;if(bd)b.velocity.y=0;}
   if(axis==2){if(ad)a.velocity.z=0;if(bd)b.velocity.z=0;}
  }
 }
};
}
