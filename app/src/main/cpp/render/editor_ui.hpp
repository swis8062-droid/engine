#pragma once
#include <GLES3/gl3.h>
#include <string>
namespace dce {
class EditorUI {
public:
 void initialize();
 void resize(int w,int h){w_=w;h_=h;}
 void draw();
 bool tap(float x,float y);
 bool ready() const{return ready_;}
private:
 int w_{0},h_{0}; bool ready_{false},sceneOpen_{true},inspectorOpen_{true},bottomOpen_{true};
 GLuint program_{0},vbo_{0}; GLint resolution_{-1},color_{-1};
 void rect(float x,float y,float w,float h,float r,float g,float b);
 void text(float x,float y,const std::string& s,float scale,float r,float g,float b);
};
}
