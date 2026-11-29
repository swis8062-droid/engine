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
struct PhysicsComponent {
 Vec3 velocity{};
 Vec3 acceleration{};
 Vec3 halfExtents{0.5f,0.5f,0.5f};
 float mass{1.0f};
 bool enabled{true};
 bool isStatic{false};
 bool useGravity{true};
};
class Registry {
public:
 EcsId create();
 bool destroy(EcsId id);
 bool alive(EcsId id) const;
 TransformComponent& transform(EcsId id);
 ColorComponent& color(EcsId id);
 TagComponent& tag(EcsId id);
 PhysicsComponent& physics(EcsId id);
 std::vector<EcsId> entities() const;
 std::vector<EcsId> findByTag(const std::string& tag) const;
 std::vector<EcsId> findTagPrefix(const std::string& prefix) const;
private:
 struct Slot { bool active{false}; TransformComponent transform{}; ColorComponent color{}; TagComponent tag{}; PhysicsComponent physics{}; };
 std::vector<Slot> slots_;
};
}
