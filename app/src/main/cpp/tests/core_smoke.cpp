#include "../core/math.hpp"
#include "../scene/ecs.hpp"
#include <cassert>
int main(){
 dce::Vec3 v{3,4,0}; assert(v.length()==5.0f);
 dce::Registry r; auto id=r.create(); assert(r.alive(id)); r.transform(id).position={1,2,3}; r.tag(id).tag="test"; assert(r.entities().size()==1); assert(r.destroy(id)); assert(!r.alive(id));
}
