#include "agent.hpp"
#include <cmath>
namespace dce::ai {
static float clamp01(float v){return std::max(0.0f,std::min(1.0f,v));}
void Personality::normalize(){curiosity=clamp01(curiosity);kindness=clamp01(kindness);courage=clamp01(courage);energy=clamp01(energy);chaos=clamp01(chaos);}
void Relationship::normalize(){trust=clamp01(trust);friendship=clamp01(friendship);fear=clamp01(fear);rivalry=clamp01(rivalry);}
float Goal::score()const{return active?clamp01(urgency)*clamp01(value):0.0f;}
Brain::Brain(std::string n):name(std::move(n)),rng_(std::random_device{}()){}
void Brain::remember(std::string s,std::string e,float i,float t){memories_.push_back({std::move(s),std::move(e),clamp01(i),t});if(memories_.size()>128){auto it=std::min_element(memories_.begin(),memories_.end(),[](const Memory&a,const Memory&b){return a.importance<b.importance;});memories_.erase(it);}}
const std::vector<Memory>& Brain::memories()const{return memories_;}
std::vector<Memory> Brain::recall(const std::string&s)const{std::vector<Memory> out;for(auto&m:memories_)if(m.subject==s)out.push_back(m);return out;}
void Brain::setRelationship(const std::string&s,Relationship r){r.normalize();relations_[s]=r;}
Relationship Brain::relationship(const std::string&s)const{auto it=relations_.find(s);return it==relations_.end()?Relationship{}:it->second;}
void Brain::addGoal(Goal g){goals_.push_back(std::move(g));}
void Brain::setGoalActive(const std::string& n,bool active){for(auto& g:goals_)if(g.name==n)g.active=active;}
void Brain::clearMemories(){memories_.clear();}
const Goal* Brain::bestGoal()const{const Goal*best=nullptr;float score=-1;for(auto&g:goals_)if(g.active&&g.score()>score){score=g.score();best=&g;}return best;}
Action Brain::choose(const std::vector<Action>&a){if(a.empty())return {"idle",0};float best=-1e9f;std::vector<Action> ties;for(auto x:a){x.utility+=personality.chaos*0.12f; if(x.utility>best+0.0001f){best=x.utility;ties={x};}else if(std::fabs(x.utility-best)<0.0001f)ties.push_back(x);}std::uniform_int_distribution<size_t>d(0,ties.size()-1);return ties[d(rng_)];}
void Brain::updateMood(float dt){if(dt<=0)return;float k=std::min(dt*0.2f,1.0f);if(mood==Mood::Excited&&personality.energy<0.35f)mood=Mood::Calm;else if(mood==Mood::Afraid&&personality.courage>0.75f)mood=Mood::Curious;else if(mood==Mood::Angry&&personality.kindness>0.75f)mood=Mood::Calm;(void)k;}
void Dialogue::add(const std::string&k,DialogueLine l){lines_[k].push_back(std::move(l));}
std::string Dialogue::pick(const std::string&k,Mood m,float trust)const{auto it=lines_.find(k);if(it==lines_.end())return {};const DialogueLine*best=nullptr;for(auto&l:it->second)if(trust>=l.minTrust&&(l.mood==m||l.mood==Mood::Calm)){if(!best||l.minTrust>best->minTrust)best=&l;}return best?best->text:std::string{};}
void Director::addEvent(CircusEvent e){events_.push_back(std::move(e));}
const CircusEvent* Director::select(float chaos,float excitement){const CircusEvent*best=nullptr;float score=-1;for(auto&e:events_)if(e.cooldown<=0){float s=e.intensity*(clamp01(chaos)+clamp01(excitement))*0.5f;if(s>score){score=s;best=&e;}}return best;}
void Director::tick(float dt){for(auto&e:events_)e.cooldown=std::max(0.0f,e.cooldown-dt);}
}
