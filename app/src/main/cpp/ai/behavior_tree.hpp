#pragma once
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
namespace dce::ai {
enum class NodeStatus { Success, Failure, Running };
struct Context {
 std::unordered_map<std::string,float> values;
 std::unordered_map<std::string,bool> flags;
 float get(const std::string& key,float fallback=0.0f) const;
 bool flag(const std::string& key,bool fallback=false) const;
};
class Node { public: virtual ~Node()=default; virtual NodeStatus tick(Context&)=0; virtual void reset(){}; };
using NodePtr=std::shared_ptr<Node>;
class Condition final:public Node { public: explicit Condition(std::function<bool(Context&)> fn):fn_(std::move(fn)){} NodeStatus tick(Context& c) override; private: std::function<bool(Context&)> fn_; };
class ActionNode final:public Node { public: explicit ActionNode(std::function<NodeStatus(Context&)> fn):fn_(std::move(fn)){} NodeStatus tick(Context& c) override; private: std::function<NodeStatus(Context&)> fn_; };
class Sequence final:public Node { public: explicit Sequence(std::vector<NodePtr> children); NodeStatus tick(Context&) override; void reset() override; private: std::vector<NodePtr> children_; std::size_t current_{0}; };
class Selector final:public Node { public: explicit Selector(std::vector<NodePtr> children); NodeStatus tick(Context&) override; void reset() override; private: std::vector<NodePtr> children_; std::size_t current_{0}; };
class Inverter final:public Node { public: explicit Inverter(NodePtr child):child_(std::move(child)){} NodeStatus tick(Context&) override; void reset() override; private: NodePtr child_; };
class Repeat final:public Node { public: Repeat(NodePtr child,unsigned count=1):child_(std::move(child)),count_(count){} NodeStatus tick(Context&) override; void reset() override; private: NodePtr child_; unsigned count_,completed_{0}; };
}