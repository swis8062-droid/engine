#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
#include <random>
#include <algorithm>
namespace dce::ai {
enum class Mood { Calm, Happy, Curious, Afraid, Angry, Sad, Excited };
struct Personality { float curiosity{0.5f}, kindness{0.5f}, courage{0.5f}, energy{0.5f}, chaos{0.5f}; void normalize(); };
struct Memory { std::string subject,event; float importance{0.5f}, time{0.0f}; };
struct Relationship { float trust{0.0f}, friendship{0.0f}, fear{0.0f}, rivalry{0.0f}; void normalize(); };
struct Goal { std::string name; float urgency{0.5f}, value{0.5f}; bool active{true}; float score() const; };
struct Action { std::string name; float utility{0.0f}; };
class Brain {
public:
 explicit Brain(std::string name="NPC");
 std::string name; Personality personality; Mood mood{Mood::Calm};
 void remember(std::string subject,std::string event,float importance,float time);
 const std::vector<Memory>& memories() const;
 std::vector<Memory> recall(const std::string& subject) const;
 void setRelationship(const std::string& subject,Relationship value);
 Relationship relationship(const std::string& subject) const;
 void addGoal(Goal goal); void setGoalActive(const std::string& name,bool active); void clearMemories(); const Goal* bestGoal() const;
 Action choose(const std::vector<Action>& actions);
 void updateMood(float deltaSeconds);
private:
 std::vector<Memory> memories_; std::unordered_map<std::string,Relationship> relations_; std::vector<Goal> goals_; std::mt19937 rng_;
};
struct DialogueLine { std::string text; Mood mood{Mood::Calm}; float minTrust{0.0f}; };
class Dialogue {
public: void add(const std::string& key,DialogueLine line); std::string pick(const std::string& key,Mood mood,float trust=0.0f) const;
private: std::unordered_map<std::string,std::vector<DialogueLine>> lines_;
};
struct CircusEvent { std::string name; float intensity{0.5f}, cooldown{0.0f}; };
class Director {
public: void addEvent(CircusEvent e); const CircusEvent* select(float chaos,float excitement); void tick(float dt);
private: std::vector<CircusEvent> events_; std::mt19937 rng_;
};
}
