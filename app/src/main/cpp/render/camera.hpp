#pragma once
#include "../core/math.hpp"
namespace dce {
class Camera {
public:
 void setAspect(float aspect){aspect_=aspect>0?aspect:1.0f;}
 void orbit(float dx,float dy){
  yaw_+=dx*0.006f;pitch_+=dy*0.006f;
  if(pitch_>1.45f)pitch_=1.45f;if(pitch_<-1.45f)pitch_=-1.45f;
 }
 void zoom(float delta){distance_-=delta;if(distance_<2.0f)distance_=2.0f;if(distance_>12.0f)distance_=12.0f;}
 Mat4 projection()const{return Mat4::perspective(1.04719755f,aspect_,0.1f,100.0f);}
 Mat4 view()const{
  const float cp=std::cos(pitch_);
  Vec3 eye{target_.x+distance_*cp*std::sin(yaw_),target_.y+distance_*std::sin(pitch_),target_.z+distance_*cp*std::cos(yaw_)};
  return Mat4::lookAt(eye,target_,{0,1,0});
 }
private:
 Vec3 target_{0,0,0};float aspect_{1.0f},yaw_{0.35f},pitch_{0.18f},distance_{4.2f};
};
}
