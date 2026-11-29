#pragma once
namespace dce {
class Renderer {
public:
    void initialize();
    void resize(int width, int height);
    void draw(float timeSeconds);
private:
    int width_{0}, height_{0};
    bool ready_{false};
};
}
