#include "world.hpp"
namespace dce {
EntityId World::createEntity(const std::string& name) {
    const EntityId id = nextId_++;
    entities_.push_back(Entity{id,name,{}, {},true});
    return id;
}
Entity* World::find(EntityId id) {
    for (auto& entity : entities_) if (entity.id == id) return &entity;
    return nullptr;
}
void World::clear() {
    entities_.clear();
    nextId_ = 1;
}
}
