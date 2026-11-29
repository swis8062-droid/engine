#pragma once
#include <algorithm>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include "../core/math.hpp"

namespace dce {
using SceneNodeId = std::uint32_t;

struct SceneTransform {
    Vec3 position{};
    Vec3 rotationRadians{};
    Vec3 scale{1.0f, 1.0f, 1.0f};
};

struct SceneNode {
    SceneNodeId id{0};
    SceneNodeId parent{0};
    SceneTransform local{};
    bool active{true};
    std::vector<SceneNodeId> children;
};

class SceneGraph {
public:
    SceneNodeId createNode(SceneNodeId parent = 0) {
        if (parent != 0 && !contains(parent)) return 0;
        const SceneNodeId id = nextId_++;
        nodes_.emplace(id, SceneNode{id, parent, {}, true, {}});
        if (parent != 0) nodes_.at(parent).children.push_back(id);
        return id;
    }

    bool contains(SceneNodeId id) const { return nodes_.find(id) != nodes_.end(); }
    SceneNode* get(SceneNodeId id) {
        auto it = nodes_.find(id);
        return it == nodes_.end() ? nullptr : &it->second;
    }
    const SceneNode* get(SceneNodeId id) const {
        auto it = nodes_.find(id);
        return it == nodes_.end() ? nullptr : &it->second;
    }

    bool setParent(SceneNodeId id, SceneNodeId parent) {
        if (!contains(id) || (parent != 0 && !contains(parent)) || id == parent) return false;
        for (SceneNodeId p = parent; p != 0;) {
            if (p == id) return false;
            const SceneNode* node = get(p);
            if (!node) break;
            p = node->parent;
        }
        SceneNode& node = nodes_.at(id);
        if (node.parent == parent) return true;
        detachFromParent(id);
        node.parent = parent;
        if (parent != 0) nodes_.at(parent).children.push_back(id);
        return true;
    }

    bool destroyNode(SceneNodeId id) {
        if (!contains(id)) return false;
        detachFromParent(id);
        destroyRecursive(id);
        return true;
    }

    Mat4 localMatrix(SceneNodeId id) const {
        const SceneNode* node = get(id);
        if (!node) return Mat4::identity();
        const auto& t = node->local;
        Mat4 result = Mat4::translation(t.position);
        result = Mat4::multiply(result, Mat4::rotationY(t.rotationRadians.y));
        result = Mat4::multiply(result, Mat4::rotationX(t.rotationRadians.x));
        result = Mat4::multiply(result, Mat4::rotationZ(t.rotationRadians.z));
        return Mat4::multiply(result, Mat4::scale(t.scale));
    }

    Mat4 worldMatrix(SceneNodeId id) const {
        if (!contains(id)) return Mat4::identity();
        Mat4 result = localMatrix(id);
        SceneNodeId parent = get(id)->parent;
        while (parent != 0) {
            result = Mat4::multiply(localMatrix(parent), result);
            const SceneNode* node = get(parent);
            if (!node) break;
            parent = node->parent;
        }
        return result;
    }

    void clear() { nodes_.clear(); nextId_ = 1; }
    std::size_t size() const { return nodes_.size(); }

private:
    void detachFromParent(SceneNodeId id) {
        SceneNode& node = nodes_.at(id);
        if (node.parent == 0) return;
        auto& siblings = nodes_.at(node.parent).children;
        siblings.erase(std::remove(siblings.begin(), siblings.end(), id), siblings.end());
        node.parent = 0;
    }
    void destroyRecursive(SceneNodeId id) {
        auto it = nodes_.find(id);
        if (it == nodes_.end()) return;
        const auto children = it->second.children;
        for (SceneNodeId child : children) destroyRecursive(child);
        nodes_.erase(id);
    }

    SceneNodeId nextId_{1};
    std::unordered_map<SceneNodeId, SceneNode> nodes_;
};
}
