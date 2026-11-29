#include "controller.hpp"
namespace dce::ai {
void CharacterControl::takeControl(){mode=ControlMode::Manual;manualVelocity={};}
void CharacterControl::releaseControl(){mode=ControlMode::Autonomous;manualVelocity={};actionOverride=false;}
void CharacterControl::pause(){mode=ControlMode::Paused;manualVelocity={};}
void CharacterControl::setManualVelocity(Vec3 v){if(mode==ControlMode::Manual)manualVelocity=v;}
void CharacterControl::setActionOverride(Action a){manualAction=std::move(a);actionOverride=true;}
void CharacterControl::clearActionOverride(){actionOverride=false;}
Action CharacterControl::resolve(const Action& a)const{if(mode==ControlMode::Paused)return {"paused",0};if(mode==ControlMode::Manual&&actionOverride)return manualAction;return a;}
Vec3 CharacterControl::resolveVelocity(const Vec3& v)const{if(mode==ControlMode::Paused)return {};if(mode==ControlMode::Manual)return manualVelocity;return v;}
void CharacterEditor::setName(const std::string& n){brain_.name=n;}
void CharacterEditor::setPersonality(Personality p){p.normalize();brain_.personality=p;}
void CharacterEditor::setMood(Mood m){brain_.mood=m;}
void CharacterEditor::setGoalActive(const std::string& n,bool active){for(auto& g:brain_.goals_)if(g.name==n)g.active=active;}
void CharacterEditor::addGoal(Goal g){brain_.addGoal(std::move(g));}
void CharacterEditor::clearMemories(){brain_.memories_.clear();}
}