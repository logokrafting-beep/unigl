#include "unigl.h"
#include <fstream>
#include <sstream>

static inline std::string loadFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        uni::log(uni::LOG_ERROR, "Can't open: ", path);
        return {};
    }
    std::stringstream ss;
    ss << f.rdbuf();
    uni::log(uni::LOG_INFO, "File loaded (", path, ")");
    return ss.str();
}

unigl::Window::Window(unsigned const int w, unsigned const int h)
    : isOpen(true)
    , width(w)
    , height(h)
    , title("UNIGL Renderer")
    , flags(WINDOW_FLAG_NONE)
    , GLFwindow(nullptr)
    , glwf(false)
{
    if (!glfwInit()) {
        uni::log(uni::LOG_FAIL, "GLFW init failed");
        return;
    }
    glwf = true;
    uni::log(uni::LOG_INFO, "GLFW succesfully inited");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFwindow = glfwCreateWindow(w, h, "unigl Renderer", nullptr, nullptr);
    if (!GLFwindow) {
        glfwTerminate();
        uni::log(uni::LOG_FAIL, "GLFW window creating failed");
        return;
    }
    uni::log(uni::LOG_INFO, "GLFW window succesfully created");

    frameStartTime = std::chrono::steady_clock::now();
    frameEndTime = frameStartTime;

    glfwMakeContextCurrent(GLFwindow);
    glfwSwapInterval(1);
    uni::log(uni::LOG_INFO, "Window running with Vsync", "\n\t - (...FLAG_VSYNC_ON)");

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        uni::log(uni::LOG_FAIL, "GLEW init failed");
        glfwTerminate();
        return;
    }
    uni::log(uni::LOG_INFO, "GLEW succesfully inited");
    initGL();
}

unigl::Window::Window(unsigned const int w, unsigned const int h, const std::string& title, unsigned int flags)
    : isOpen(true)
    , width(w)
    , height(h)
    , title(title)
    , flags(flags)
    , GLFwindow(nullptr) 
    , glwf(false)
{
    if (!glfwInit()) {
        uni::log(uni::LOG_FAIL, "GLFW init failed");
        return;
    }
    glwf = true;
    uni::log(uni::LOG_INFO, "GLFW succesfully inited");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFwindow = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);
    if (!GLFwindow) {
        glfwTerminate();
        uni::log(uni::LOG_FAIL, "GLFW window creating failed");
        return;
    }
    uni::log(uni::LOG_INFO, "GLFW window succesfully created");

    frameStartTime = std::chrono::steady_clock::now();
    frameEndTime = frameStartTime;

    glfwMakeContextCurrent(GLFwindow);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        uni::log(uni::LOG_FAIL, "GLEW init failed");
        glfwTerminate();
        return;
    }
    if (flags & WINDOW_FLAG_VSYNC_ON) {
        glfwSwapInterval(1);
        uni::log(uni::LOG_INFO, "Window running with Vsync", "\n\t - (...FLAG_VSYNC_ON)");
    }
    else {
        glfwSwapInterval(0);
    }

    initGL();
}

unigl::Window::~Window() {
    close();
}

void unigl::Window::initGL() {
    // 2. VAO + VBO
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 4 * 2 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glBindVertexArray(0);
    glViewport(0, 0, width, height);

    if (flags & WINDOW_FLAG_ALPHA_CHANNEL){
        // Set up alpha channel
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        uni::log(uni::LOG_INFO, "GL running with alpha channel", "\n\t - (...FLAG_ALPHA)");
    }

    textureReady = true;
    uni::log(uni::LOG_INFO, "GL inited");

    // Shaders
    defaultShader = Shader("VertexShader.vert", "FragmentShader.frag");
    if (!defaultShader.valid()) {
        uni::log(uni::LOG_FAIL, "Shader doesn't valid");
        return;
    }
    uni::log(uni::LOG_INFO, "Default shader loaded by path:", 
        "\n\t - vert: ", defaultShader.getShaderVsPath(), 
        "\n\t - frag: ", defaultShader.getShaderFsPath()
    );
}

void unigl::Window::resize() {
    if (flags & WINDOW_FLAG_ADAPTIVE_RESIZING) {
        int w, h; glfwGetWindowSize(GLFwindow, &w, &h);

        if (width != w || height != h) {
            // without setWindowSize by GL??
            glfwSetWindowSize(GLFwindow, w, h);
            glViewport(0, 0, w, h);
            width = w; height = h;

            uni::log(uni::LOG_INFO, "Window resized, new size ", w, ":", h, "\n\t- (...FLAG_ADAPTIVE_RESIZING)");
        }     
    }
}

void unigl::Window::update() {
    resize();
    setFrameEndTime();
    setFrameTime();
    setFrameStartTime();
}

void unigl::Window::clear() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void unigl::Window::clear(const Color& c) {
    glClearColor(c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void unigl::Window::draw(const Drawable& d) {
    d.draw(*this);
}

void unigl::Window::display() {
    glBindVertexArray(0);
    glfwSwapBuffers(GLFwindow);
    glfwPollEvents();
}

void unigl::Window::close() {
    uni::log(uni::LOG_INFO, "Window close called");
    if (textureReady) {
        glDeleteVertexArrays(1, &vao);
        uni::log(uni::LOG_INFO, "GL buffer VAO deleted");

        glDeleteBuffers(1, &vbo);
        uni::log(uni::LOG_INFO, "GL buffer VBO deleted");
        textureReady = false;        
    }
    if (GLFwindow) {
        glfwDestroyWindow(GLFwindow);
        uni::log(uni::LOG_INFO, "GLFW Window destroied");
        GLFwindow = nullptr;
    }   
    if (glwf) {
        glfwTerminate();
        glwf = false;
        uni::log(uni::LOG_INFO, "GLFW terminated");
    }   
    isOpen = false;
}

bool unigl::Window::shouldClose() {
    if (!GLFwindow) return true;
    return glfwWindowShouldClose(GLFwindow) != 0;
}

void unigl::Window::setFrameStartTime() {
    frameStartTime = std::chrono::steady_clock::now();
}
void unigl::Window::setFrameEndTime() {
    frameEndTime = std::chrono::steady_clock::now();
}
void unigl::Window::setFrameTime() {
    auto diff = frameEndTime - frameStartTime;
    frameTime = std::chrono::duration<float>(diff).count();
}