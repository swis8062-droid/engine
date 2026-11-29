#pragma once
#include <memory>
#include <vector>
namespace dce {
class System {public:virtual ~System()=default;virtual void update(float deltaSeconds)=0;};
class SystemScheduler {
public:
 void add(std::unique_ptr<System> system){systems_.push_back(std::move(system));}
 void update(float dt){for(auto& system:systems_)system->update(dt);}
 std::size_t size()const{return systems_.size();}
private:std::vector<std::unique_ptr<System>> systems_;
};
}
