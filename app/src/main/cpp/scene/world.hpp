#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "../core/math.hpp"

namespace dce {
using EntityId = std::uint32_t;
struct Entity {
    EntityId id{0};
    std::string name;
    Vec3 position{};
    Color tint{};
    bool active{true};
};
class World {
public:
    EntityId createEntity(const std::string& name);
    Entity* find(EntityId id);
    const std::vector<Entity>& entities() const { return entities_; }
    void clear();
private:
    EntityId nextId_{1};
    std::vector<Entity> entities_;
};
}
