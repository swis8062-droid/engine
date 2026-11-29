#pragma once
namespace dce {
struct InputState {
 bool pointerDown{false};
 float pointerX{0}, pointerY{0};
 float pointerDeltaX{0}, pointerDeltaY{0};
 void beginFrame(){ pointerDeltaX=pointerDeltaY=0; }
 void updatePointer(bool down,float x,float y){
  if(down){ if(pointerDown){pointerDeltaX=x-pointerX;pointerDeltaY=y-pointerY;} }
  pointerDown=down; pointerX=x; pointerY=y;
 }
};
}
