#include "ecs.hpp"
#include <stdexcept>
namespace dce {
EcsId Registry::create(){ slots_.push_back(Slot{}); slots_.back().active=true; return static_cast<EcsId>(slots_.size()); }
bool Registry::alive(EcsId id) const { return id>0 && id<=slots_.size() && slots_[id-1].active; }
bool Registry::destroy(EcsId id){ if(!alive(id)) return false; slots_[id-1].active=false; return true; }
TransformComponent& Registry::transform(EcsId id){ if(!alive(id)) throw std::out_of_range("invalid entity"); return slots_[id-1].transform; }
ColorComponent& Registry::color(EcsId id){ if(!alive(id)) throw std::out_of_range("invalid entity"); return slots_[id-1].color; }
TagComponent& Registry::tag(EcsId id){ if(!alive(id)) throw std::out_of_range("invalid entity"); return slots_[id-1].tag; }
PhysicsComponent& Registry::physics(EcsId id){ if(!alive(id)) throw std::out_of_range("invalid entity"); return slots_[id-1].physics; }
std::vector<EcsId> Registry::entities() const { std::vector<EcsId> out; for(EcsId i=1;i<=slots_.size();++i) if(alive(i)) out.push_back(i); return out; }
}
