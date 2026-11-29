#pragma once
namespace dce {
class FrameClock {
public:
 void reset(double nowSeconds){ last_=nowSeconds; delta_=0; elapsed_=0; initialized_=true; }
 float tick(double nowSeconds){
  if(!initialized_){ reset(nowSeconds); return 0; }
  double raw=nowSeconds-last_; last_=nowSeconds;
  if(raw<0) raw=0;
  if(raw>0.1) raw=0.1;
  delta_=static_cast<float>(raw); elapsed_+=delta_; return delta_;
 }
 float delta() const{return delta_;}
 float elapsed() const{return elapsed_;}
private:
 double last_{0}; float delta_{0},elapsed_{0}; bool initialized_{false};
};
}
