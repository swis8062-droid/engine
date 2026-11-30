#pragma once
#include <GLES3/gl3.h>
#include "../core/math.hpp"
#include "camera.hpp"
#include "editor_ui.hpp"
namespace dce {
class Renderer {
public:
 void initialize();
 void resize(int width,int height);
 void draw(float timeSeconds);
 void orbitCamera(float dx,float dy){camera_.orbit(dx,dy);}
 void zoomCamera(float delta){camera_.zoom(delta);}\n bool uiTap(float x,float y){return ui_.tap(x,y);}\n bool uiReady() const{return ui_.ready();}
 bool ready() const{return ready_;}
private:
 int width_{0},height_{0};
 bool ready_{false};
 GLuint program_{0},vao_{0},vbo_{0},ebo_{0};
 GLint mvpUniform_{-1},modelUniform_{-1},timeUniform_{-1};
 GLint lightDirectionUniform_{-1},lightColorUniform_{-1},ambientUniform_{-1},tintUniform_{-1};
 Camera camera_;\n EditorUI ui_;
};
}
