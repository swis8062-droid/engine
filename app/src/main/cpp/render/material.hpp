#pragma once
#include <algorithm>
#include <cstdint>
#include "../core/math.hpp"

namespace dce {

enum class MaterialMode : std::uint8_t {
    Opaque,
    Transparent,
    Unlit
};

// CPU-side material description. Texture handles are reserved for the asset system.
struct Material {
    Color baseColor{1.0f, 1.0f, 1.0f, 1.0f};
    Color emissive{0.0f, 0.0f, 0.0f, 1.0f};
    float metallic{0.0f};
    float roughness{1.0f};
    float alpha{1.0f};
    MaterialMode mode{MaterialMode::Opaque};
    std::uint32_t baseColorTexture{0};
    std::uint32_t normalTexture{0};
    std::uint32_t emissiveTexture{0};

    void normalize() {
        metallic = std::clamp(metallic, 0.0f, 1.0f);
        roughness = std::clamp(roughness, 0.04f, 1.0f);
        alpha = std::clamp(alpha, 0.0f, 1.0f);
        baseColor.r = std::clamp(baseColor.r, 0.0f, 1.0f);
        baseColor.g = std::clamp(baseColor.g, 0.0f, 1.0f);
        baseColor.b = std::clamp(baseColor.b, 0.0f, 1.0f);
        baseColor.a = std::clamp(baseColor.a, 0.0f, 1.0f);
    }

    bool isTransparent() const {
        return mode == MaterialMode::Transparent || alpha < 0.999f || baseColor.a < 0.999f;
    }
};

enum class LightType : std::uint8_t {
    Directional,
    Point
};

struct Light {
    LightType type{LightType::Directional};
    Vec3 position{};
    Vec3 direction{0.0f, -1.0f, 0.0f};
    Color color{1.0f, 1.0f, 1.0f, 1.0f};
    float intensity{1.0f};
    float range{10.0f};

    void normalize() {
        intensity = std::max(0.0f, intensity);
        range = std::max(0.01f, range);
        direction = direction.normalized();
    }
};

}
