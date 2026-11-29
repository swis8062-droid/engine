#pragma once
#include <memory>
#include <vector>
#include <algorithm>
namespace dce {
class System {public:virtual ~System()=default;virtual void update(float deltaSeconds)=0;};
class SystemScheduler {
 struct Entry { int priority; std::unique_ptr<System> system; };
public:
 // Lower priority values run first. Equal priorities preserve insertion order.
 void add(std::unique_ptr<System> system,int priority=0){
  entries_.push_back({priority,std::move(system)});
  std::stable_sort(entries_.begin(),entries_.end(),[](const Entry&a,const Entry&b){return a.priority<b.priority;});
 }
 void update(float dt){for(auto& entry:entries_)entry.system->update(dt);}
 std::size_t size()const{return entries_.size();}
private:std::vector<Entry> entries_;
};
}
