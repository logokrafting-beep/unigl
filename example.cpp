#include "unigl.h"

int main() {
    uni::setLogLevel(uni::LOG_ALL);
    const int W = 1280, H = 720;
    unigl::Window window(W, H, "UNIGL", WINDOW_FLAG_VSYNC_ON | WINDOW_FLAG_ADAPTIVE_RESIZING | WINDOW_FLAG_ALPHA_CHANNEL);

    unigl::Shader sh(window.getDefaultVsShader(), "Test.frag");
    
    unigl::Triangle tri({ 0,0 }, { W / 2, H }, { W, 0 }, unigl::colors::WHITE);
    
    sh.use();
    sh.setVec2("uResolution", W, H);
    sh.setFloat("uTime", 0.0f);

    tri.addShader(sh);

    float time = 0.0f;

    while (!window.shouldClose()) {
        window.update();
        
        // update
        time += window.getFrameTime();
        sh.setFloat("uTime", time);

        // draw
        window.clear(unigl::colors::BLACK);
        window.draw(tri);
        window.display();
    }
    window.close();

    return 0;
}