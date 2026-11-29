#pragma once
#include <GLES3/gl3.h>
namespace dce {
class Renderer {
public:
 void initialize();
 void resize(int width,int height);
 void draw(float timeSeconds);
 bool ready() const{return ready_;}
private:
 int width_{0},height_{0};
 bool ready_{false};
 GLuint program_{0},vao_{0},vbo_{0};
};
}
