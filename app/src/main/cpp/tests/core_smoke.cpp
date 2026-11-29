#include "../core/math.hpp"
#include "../core/frame_clock.hpp"
#include "../core/input.hpp"
#include "../core/system.hpp"
#include "../scene/ecs.hpp"
#include "../scene/scene_graph.hpp"
#include "../render/material.hpp"
#include "../render/mesh.hpp"
#include "../physics/physics.hpp"
#include "../ai/agent.hpp"
#include "../ai/behavior_tree.hpp"
#include "../ai/controller.hpp"
#include "../scene/nav_grid.hpp"
#include <cassert>
#include <cmath>
#include <memory>
struct CountSystem : dce::System { int* output; int value; CountSystem(int* o,int v):output(o),value(v){} void update(float) override { *output=*output*10+value; } };
int main(){
 dce::Vec3 v{3,4,0};assert(std::fabs(v.length()-5.0f)<1e-5f);
 assert(std::fabs(dce::Vec3::dot({1,0,0},{0,1,0}))<1e-5f);
 dce::Registry r;auto id=r.create();assert(r.alive(id));r.transform(id).position={1,2,3};r.tag(id).tag="test";assert(r.entities().size()==1);assert(r.findByTag("test").size()==1&&r.findTagPrefix("te").size()==1&&r.findByTag("missing").empty());assert(r.destroy(id));assert(!r.alive(id));
 dce::SceneGraph graph;auto root=graph.createNode();auto child=graph.createNode(root);assert(root&&child&&graph.size()==2);graph.get(root)->local.position={2,0,0};graph.get(child)->local.position={0,3,0};auto wm=graph.worldMatrix(child);assert(std::fabs(wm.m[12]-2.0f)<1e-5f&&std::fabs(wm.m[13]-3.0f)<1e-5f);assert(!graph.setParent(root,child));auto detached=graph.createNode();assert(graph.setParent(detached,child));assert(graph.get(detached)->parent==child);assert(graph.destroyNode(child));assert(!graph.contains(child)&&!graph.contains(detached));assert(graph.size()==1);
 auto cubeMesh=dce::makeCube();assert(cubeMesh.valid()&&cubeMesh.vertices.size()==24&&cubeMesh.indices.size()==36);auto planeMesh=dce::makePlane(2.0f);assert(planeMesh.valid()&&planeMesh.vertices.size()==4&&planeMesh.indices.size()==6);auto sphereMesh=dce::makeSphere(1.0f,8,12);assert(sphereMesh.valid()&&sphereMesh.vertices.size()==117&&sphereMesh.indices.size()==576);assert(!dce::makeCube(-1.0f).valid());auto cylinder=dce::makeCylinder(0.5f,1.0f,10);assert(cylinder.valid()&&dce::validateMesh(cylinder));auto cone=dce::makeCone(0.5f,1.0f,10);assert(cone.valid()&&dce::validateMesh(cone));assert(dce::validateMesh(cubeMesh)&&dce::validateMesh(planeMesh)&&dce::validateMesh(sphereMesh));
 dce::Material material;material.metallic=2.0f;material.roughness=0.0f;material.alpha=0.25f;material.normalize();assert(material.metallic==1.0f&&material.roughness>=0.04f&&material.alpha==0.25f);assert(material.isTransparent());dce::Light light;light.direction={0,-5,0};light.intensity=-2.0f;light.normalize();assert(std::fabs(light.direction.y+1.0f)<1e-5f&&light.intensity==0.0f);
 auto projection=dce::Mat4::perspective(1.0f,1.6f,0.1f,100.0f);assert(projection.m[0]!=0&&projection.m[5]!=0);
 auto view=dce::Mat4::lookAt({0,0,3},{0,0,0},{0,1,0});assert(view.m[14]!=0);
 dce::InputState input;input.updatePointer(true,20,30);input.updatePointer(true,24,38);assert(input.pointerDeltaX==4&&input.pointerDeltaY==8);input.updatePointer(false,24,38);assert(!input.pointerDown);
 dce::FrameClock clock;clock.reset(10.0);assert(clock.tick(10.016)>0.015f);assert(clock.tick(10.5)<=0.1f);
 int order=0;dce::SystemScheduler scheduler;scheduler.add(std::make_unique<CountSystem>(&order,3),30);scheduler.add(std::make_unique<CountSystem>(&order,1),10);scheduler.add(std::make_unique<CountSystem>(&order,2),20);assert(scheduler.size()==3);scheduler.update(0.016f);assert(order==123);
 dce::ai::Brain npc("Pomni");npc.personality.curiosity=0.9f;npc.remember("player","met at tent",0.8f,1.0f);assert(npc.recall("player").size()==1);npc.setRelationship("player",{0.7f,0.6f,0.1f,0.0f});assert(npc.relationship("player").trust==0.7f);npc.addGoal({"explore",0.9f,0.8f});assert(npc.bestGoal()&&npc.bestGoal()->name=="explore");auto action=npc.choose({{"idle",0.1f},{"explore",0.8f}});assert(action.name=="explore");dce::ai::Dialogue dialogue;dialogue.add("greet",{"Hello!",dce::ai::Mood::Calm,0.0f});assert(dialogue.pick("greet",dce::ai::Mood::Happy,0.0f)=="Hello!");dce::ai::Director director;director.addEvent({"glitch",0.9f,0.0f});assert(director.select(0.8f,0.8f)!=nullptr);director.tick(1.0f);
 dce::Registry pr;auto falling=pr.create();pr.transform(falling).position={0,3,0};pr.physics(falling).useGravity=true;dce::PhysicsSystem ps;ps.step(pr,0.05f);assert(pr.transform(falling).position.y<3.0f);
 auto floor=pr.create();pr.physics(floor).isStatic=true;pr.physics(floor).useGravity=false;pr.physics(floor).halfExtents={5,0.5f,5};pr.transform(floor).position={0,-1,0};
 pr.transform(falling).position={0,-0.4f,0};pr.physics(falling).velocity={0,-2,0};ps.step(pr,0.016f);assert(pr.transform(falling).position.y>=-0.01f);assert(pr.physics(falling).velocity.y==0);
 dce::ai::Context ctx;ctx.flags["ready"]=true;int acts=0; auto bt=std::make_shared<dce::ai::Sequence>(std::vector<dce::ai::NodePtr>{
  std::make_shared<dce::ai::Condition>([](dce::ai::Context& c){return c.flag("ready");}),
  std::make_shared<dce::ai::ActionNode>([&](dce::ai::Context&){++acts;return dce::ai::NodeStatus::Success;})
 });assert(bt->tick(ctx)==dce::ai::NodeStatus::Success&&acts==1);
 auto selector=std::make_shared<dce::ai::Selector>(std::vector<dce::ai::NodePtr>{std::make_shared<dce::ai::Condition>([](dce::ai::Context&){return false;}),std::make_shared<dce::ai::ActionNode>([](dce::ai::Context&){return dce::ai::NodeStatus::Success;})});assert(selector->tick(ctx)==dce::ai::NodeStatus::Success);
 dce::NavGrid grid(5,5);assert(grid.valid());grid.setBlocked({2,2});auto path=grid.findPath({0,0},{4,4});assert(path.size()==9);assert(path.front().x==0&&path.front().y==0);assert(path.back().x==4&&path.back().y==4);assert(grid.findPath({2,2},{4,4}).empty());

 dce::ai::Brain editable("NPC");editable.addGoal({"perform",0.8f,0.8f});dce::ai::CharacterEditor editor(editable);editor.setName("Jester");dce::ai::Personality traits;traits.chaos=1.5f;editor.setPersonality(traits);assert(editable.name=="Jester"&&editable.personality.chaos==1.0f);editor.setGoalActive("perform",false);assert(editable.bestGoal()==nullptr);editor.setMood(dce::ai::Mood::Excited);assert(editable.mood==dce::ai::Mood::Excited);
 dce::ai::CharacterControl control;assert(control.acceptsAI());control.takeControl();assert(control.acceptsPlayerInput()&&!control.acceptsAI());control.setManualVelocity({1,0,2});auto manual=control.resolveVelocity({0,0,0});assert(manual.x==1&&manual.z==2);control.setActionOverride({"dance",1});assert(control.resolve({"idle",0}).name=="dance");control.pause();assert(control.resolveVelocity({5,5,5}).length()==0);control.releaseControl();assert(control.acceptsAI());

}
