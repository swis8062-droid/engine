#include "renderer.hpp"
#include <GLES3/gl3.h>
namespace dce {
void Renderer::initialize() { ready_ = true; glClearColor(0.08f,0.025f,0.12f,1.0f); }
void Renderer::resize(int width, int height) {
    width_ = width; height_ = height;
    glViewport(0,0,width_,height_);
}
void Renderer::draw(float timeSeconds) {
    if (!ready_) return;
    // Foundation visual: animated stage-color pulse. Full 3D pipeline is a later milestone.
    const float pulse = 0.03f * (0.5f + 0.5f * __builtin_sinf(timeSeconds * 1.7f));
    glClearColor(0.07f + pulse, 0.02f + pulse * 0.4f, 0.12f + pulse, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
}
