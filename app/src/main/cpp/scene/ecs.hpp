#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include "../core/math.hpp"

namespace dce {
using EcsId = std::uint32_t;
struct TransformComponent { Vec3 position{}; Vec3 rotation{}; Vec3 scale{1,1,1}; };
struct ColorComponent { Color color{}; };
struct TagComponent { std::string tag; };
class Registry {
public:
 EcsId create();
 bool destroy(EcsId id);
 bool alive(EcsId id) const;
 TransformComponent& transform(EcsId id);
 ColorComponent& color(EcsId id);
 TagComponent& tag(EcsId id);
 std::vector<EcsId> entities() const;
private:
 struct Slot { bool active{false}; TransformComponent transform{}; ColorComponent color{}; TagComponent tag{}; };
 std::vector<Slot> slots_;
};
}
