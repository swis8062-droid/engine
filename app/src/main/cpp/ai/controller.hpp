#pragma once
#include "agent.hpp"
#include "../core/math.hpp"
namespace dce::ai {
enum class ControlMode { Autonomous, Manual, Paused };
struct CharacterControl {
 ControlMode mode{ControlMode::Autonomous};
 Vec3 manualVelocity{};
 Action manualAction{"idle",0};
 bool actionOverride{false};
 void takeControl();
 void releaseControl();
 void pause();
 void setManualVelocity(Vec3 velocity);
 void setActionOverride(Action action);
 void clearActionOverride();
 bool acceptsAI() const{return mode==ControlMode::Autonomous;}
 bool acceptsPlayerInput() const{return mode==ControlMode::Manual;}
 Action resolve(const Action& aiAction) const;
 Vec3 resolveVelocity(const Vec3& aiVelocity) const;
};
class CharacterEditor {
public:
 explicit CharacterEditor(Brain& brain):brain_(brain){}
 void setName(const std::string& name);
 void setPersonality(Personality p);
 void setMood(Mood mood);
 void setGoalActive(const std::string& name,bool active);
 void addGoal(Goal goal);
 void clearMemories();
private: Brain& brain_;
};
}