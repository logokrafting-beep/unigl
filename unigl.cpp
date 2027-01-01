#include "unigl.h"

unigl::Color unigl::blend(const Color& c1, const Color& c2, float t) {
    auto lerp = [t](uint8_t a, uint8_t b) -> uint8_t {
        return static_cast<uint8_t>(a + (b - a) * t + 0.5f);
    };
    return Color(
        lerp(c1.r, c2.r),
        lerp(c1.g, c2.g),
        lerp(c1.b, c2.b),
        lerp(c1.a, c2.a)
    );
}

unigl::Color unigl::blend(const Color& c1, const Color& c2) {
    return Color(
        (c1.r + c2.r) / 2,
        (c1.g + c2.g) / 2,
        (c1.b + c2.b) / 2,
        (c1.a + c2.a) / 2
    );
}

std::string unigl::loadFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        uni::log(uni::LOG_ERROR, "Can't open file, by path: /", path);
        return {};
    }
    std::stringstream ss;
    ss << f.rdbuf();
    uni::log(uni::LOG_INFO, "File loaded by path: /", path);

    f.close();
    return ss.str();
}

unigl::Shader::Shader(const std::string& vsPath, const std::string& fsPath) 
    : vsPath(vsPath)
    , fsPath(fsPath) 
{
    std::string vsSrc = loadFile(vsPath);
    std::string fsSrc = loadFile(fsPath);

    if (vsSrc.empty() || fsSrc.empty()) {
        uni::log(uni::LOG_FAIL, "Shader source load failed");
        return;
    }
    program = createProgram(vsSrc.c_str(), fsSrc.c_str());
    if (!program) {
        uni::log(uni::LOG_FAIL, "Shader program creation failed");
    }
}

unigl::Shader::~Shader() {
    if (program) {
        glDeleteProgram(program);
        program = 0;
    }
}

unigl::Shader::Shader(Shader&& other) noexcept
    : program(other.program)
    , vsPath(std::move(other.vsPath))
    , fsPath(std::move(other.fsPath)) 
{
    other.program = 0;
}

unigl::Shader& unigl::Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (program) glDeleteProgram(program);
        program = other.program;
        vsPath = std::move(other.vsPath);
        fsPath = std::move(other.fsPath);
        other.program = 0;
    }
    return *this;
}

GLint unigl::Shader::uniformLocation(const char* name) const {
    return glGetUniformLocation(program, name);
}

void unigl::Shader::setFloat(const char* name, float v) const {
    glUniform1f(uniformLocation(name), v);
}

void unigl::Shader::setVec2(const char* name, float x, float y) const {
    glUniform2f(uniformLocation(name), x, y);
}

void unigl::Shader::setVec3(const char* name, float x, float y, float z) const {
    glUniform3f(uniformLocation(name), x, y, z);
}

void unigl::Shader::setVec4(const char* name, float x, float y, float z, float w) const {
    glUniform4f(uniformLocation(name), x, y, z, w);
}

void unigl::Shader::setColor(const char* name, const Color& c) const {
    glUniform4f(uniformLocation(name),
        c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f);
}


GLuint unigl::compileShader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(shader, 512, nullptr, log);
        std::cerr << "Shader error: " << log << "\n";
    }
    return shader;
}

GLuint unigl::createProgram(const char* vsSrc, const char* fsSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vsSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSrc);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint ok;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(prog, 512, nullptr, log);
        std::cerr << "Link error: " << log << "\n";
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

void unigl::Drawable::addShader(Shader& newShader) {
    shader = &newShader;
}

void unigl::Line::draw(Window& window) const {
    const float vertices[4] = { p0.x, p0.y, p1.x, p1.y };

    glBindBuffer(GL_ARRAY_BUFFER, window.getVbo());
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    Shader& sh = shader ? *shader : window.getDefaultShader();
    if (&sh == &window.getDefaultShader()) {
        sh.use();
        sh.setVec2("uResolution", (float)window.getWidth(), (float)window.getHeight());
        sh.setColor("uColor", c);
    }

    glBindVertexArray(window.getVao());
    glDrawArrays(GL_LINES, 0, 2);
}

void unigl::Triangle::draw(Window& window) const {
    const float vertices[6] = {
        v0.x, v0.y,
        v1.x, v1.y,
        v2.x, v2.y
    };

    glBindBuffer(GL_ARRAY_BUFFER, window.getVbo());
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    Shader& sh = shader ? *shader : window.getDefaultShader();
    if (&sh == &window.getDefaultShader()) {
        sh.use();
        sh.setVec2("uResolution", (float)window.getWidth(), (float)window.getHeight());
        sh.setColor("uColor", c);
    }

    glBindVertexArray(window.getVao());
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void unigl::Rectangle::draw(Window& window) const {
    const float vertices[8] = {
        v0.x,          v0.y,          // TL
        v0.x,          v0.y + height, // BL
        v0.x + width,  v0.y,          // TR
        v0.x + width,  v0.y + height  // BR
    };

    glBindBuffer(GL_ARRAY_BUFFER, window.getVbo());
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    Shader& sh = shader ? *shader : window.getDefaultShader();
    if (&sh == &window.getDefaultShader()) {
        sh.use();
        sh.setVec2("uResolution", (float)window.getWidth(), (float)window.getHeight());
        sh.setColor("uColor", c);
    }

    glBindVertexArray(window.getVao());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}
