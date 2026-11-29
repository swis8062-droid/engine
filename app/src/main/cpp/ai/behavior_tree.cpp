#include "behavior_tree.hpp"
namespace dce::ai {
float Context::get(const std::string& k,float f)const{auto i=values.find(k);return i==values.end()?f:i->second;}
bool Context::flag(const std::string& k,bool f)const{auto i=flags.find(k);return i==flags.end()?f:i->second;}
NodeStatus Condition::tick(Context& c){return fn_&&fn_(c)?NodeStatus::Success:NodeStatus::Failure;}
NodeStatus ActionNode::tick(Context& c){return fn_?fn_(c):NodeStatus::Failure;}
Sequence::Sequence(std::vector<NodePtr> c):children_(std::move(c)){}
NodeStatus Sequence::tick(Context& c){while(current_<children_.size()){auto s=children_[current_]->tick(c);if(s==NodeStatus::Running)return s;if(s==NodeStatus::Failure){reset();return s;}++current_;}reset();return NodeStatus::Success;}
void Sequence::reset(){for(auto& n:children_)if(n)n->reset();current_=0;}
Selector::Selector(std::vector<NodePtr> c):children_(std::move(c)){}
NodeStatus Selector::tick(Context& c){while(current_<children_.size()){auto s=children_[current_]->tick(c);if(s==NodeStatus::Running)return s;if(s==NodeStatus::Success){reset();return s;}++current_;}reset();return NodeStatus::Failure;}
void Selector::reset(){for(auto& n:children_)if(n)n->reset();current_=0;}
NodeStatus Inverter::tick(Context& c){if(!child_)return NodeStatus::Failure;auto s=child_->tick(c);return s==NodeStatus::Success?NodeStatus::Failure:s==NodeStatus::Failure?NodeStatus::Success:s;}
void Inverter::reset(){if(child_)child_->reset();}
NodeStatus Repeat::tick(Context& c){if(!child_||count_==0)return NodeStatus::Success;while(completed_<count_){auto s=child_->tick(c);if(s==NodeStatus::Running)return s;if(s==NodeStatus::Failure){reset();return s;}++completed_;child_->reset();}reset();return NodeStatus::Success;}
void Repeat::reset(){completed_=0;if(child_)child_->reset();}
}