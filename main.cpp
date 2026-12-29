#include "unigl.h"

int main() {
    uni::setLogLevel(uni::LOG_ALL);
    const int W = 1280, H = 720;
    unigl::Window window(W, H, "UNIGL", unigl::WINDOW_FLAG_VSYNC_ON | unigl::WINDOW_FLAG_ADAPTIVE_RESIZING);


    unigl::Rectangle rec(unigl::Vector2<float>{ 100.0f, 100.0f }, 200, 400, unigl::colors::RED);

    while (!window.shouldClose()) {
        window.update();

        rec.v0.x += 60 * window.getFrameTime();

        window.clear(unigl::colors::GRAY);
        window.draw(rec);
        window.display();
    }

    window.close();
    return 0;
}