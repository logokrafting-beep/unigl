#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <cmath>
#include <algorithm>

#include <iostream>
#include <fstream>
#include <sstream>

#include <string>
#include <cstdint>
#include <vector>

#include <chrono>

#include "uni_meta.h"
#include "uni_log.h"

using ChronoTimePoint = std::chrono::steady_clock::time_point;
using ChronoSteadyClock = std::chrono::steady_clock;

enum WindowConfigFlags {
    WINDOW_FLAG_NONE = 0,
    WINDOW_FLAG_VSYNC_ON = 1u << 0,
    WINDOW_FLAG_ADAPTIVE_RESIZING = 2u << 1,
    WINDOW_FLAG_ALPHA_CHANNEL = 3u << 2,
};

namespace unigl {
    class Window;
    struct RenderTexture;

    /// Universal-type algebraic vector 2 axis
    template <typename T>
    struct Vector2 {
        T x, y;
        Vector2(T x, T y) : x(x), y(y) {}

        inline void swap() {
            swap(x, y);
        }

        /// Algebraic vector normalizing 
        /// Returns only normalized vector, doesn't chage it
        inline const Vector2<T> normalized() const {
            T qrt = (T)std::sqrtf((x * x) + (y * y));
            return { x / qrt, y / qrt };
        }

        inline const Vector2<T> operator+(const Vector2<T>& other) {
            return Vector2<T>{ x + other.x, y + other.y };
        }
        inline const Vector2<T> operator-(const Vector2<T>& other) {
            return Vector2<T>{ x - other.x, y - other.y };
        }
        inline const Vector2<T> operator*(const Vector2<T>& other) {
            return Vector2<T>{ x * other.x, y * other.y };
        }
        inline const Vector2<T> operator/(const Vector2<T>& other) {
            return Vector2<T>{ x / other.x, y / other.y };
        }

        inline Vector2<T>& operator+=(const Vector2<T>& other) {
            x += other.x; y += other.y;
            return *this;
        }
        inline Vector2<T>& operator-=(const Vector2<T>& other) {
            x -= other.x; y -= other.y;
            return *this;
        }
        inline Vector2<T>& operator*=(const Vector2<T>& other) {
            x *= other.x; y *= other.y;
            return *this;
        }
        inline Vector2<T>& operator/=(const Vector2<T>& other) {
            x /= other.x; y /= other.y;
            return *this;
        }
    };

    /// Universal-type algebraic vector 3 axis
    template <typename T>
    struct Vector3 : Vector2<T> {
        T z;
        Vector3(T x, T y, T z) : Vector2<T>(x, y), z(z) {}
    };

    /// Universal-type algebraic vector 4 axis
    template <typename T>
    struct Vector4 : Vector3<T> {
        T w;
        Vector4(T x, T y, T z, T w) : Vector3<T>(x, y, z), w(w) {}
    };

    /// Normalize vector, vector changes
    template <typename T>
    inline void normalize(Vector2<T>& vec) {
        T qrt = (T)std::sqrtf((vec.x * vec.x) + (vec.y * vec.y));
        vec.x /= qrt; vec.y /= qrt;
    }
    /// Normalize vector, vector changes
    template <typename T>
    inline void normalize(Vector3<T>& vec) {
        T qrt = (T)std::sqrtf((vec.x * vec.x) + (vec.y * vec.y) + (vec.z * vec.z));
        vec.x /= qrt; vec.y /= qrt; vec.z /= qrt;
    }
    /// Normalize vector, vector changes
    template <typename T>
    inline void normalize(Vector4<T>& vec) {
        T qrt = (T)std::sqrtf((vec.x * vec.x) + (vec.y * vec.y) + (vec.z * vec.z) + (vec.w * vec.w));
        vec.x /= qrt; vec.y /= qrt; vec.z /= qrt; vec.w /= qrt;
    }

    template <typename T, typename W>
    struct Pair {
        T first;
        W second;
        Pair(T f, W s) : first(f), second(s) {}

        inline void swap() {
            swap(first, second);
        }
    };

    template <typename T>
    struct Matrix2 {
        T m0, m1,
            m2, m3;

        /// All sum
        inline const T sum() const {
            return m0 + m1 
                + m2 + m3;
        }
    };

    template <typename T>
    struct Matrix3 {
        T m0, m1, m2,
            m3, m4, m5,
            m6, m7, m8;

        /// All sum
        inline const T sum() const {
            return m0 + m1 + m2 
                + m3 + m4 + m5 
                + m6 + m7 + m8;
        }
    };

    template <typename T>
    struct Matrix4 {
        T m0, m1, m2, m3,
            m4, m5, m6, m7,
            m8, m9, m10, m11,
            m12, m13, m14, m15;

        /// All sum
        inline const T sum() const {
            return m0 + m1 + m2 + m3 
                + m4 + m5 + m6 + m7 
                + m8 + m9 + m10 + m11
                + m12 + m13 + m14 + m15;
        }
    };

    /// uint8_t color varible 
    struct Color {
        uint8_t r, g, b, a;
        Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
            : r(r), g(g), b(b), a(a) {}
    };

    /// Algebraic color mixing with using lerp
    Color blend(const Color& c1, const Color& c2, float t);

    /// Simple color mixing using simple average
    Color blend(const Color& c1, const Color& c2);


    /// Load from file to string (using in shaders loading)
    std::string loadFile(const std::string& path);
    
    /// OpenGL vertex and fragment shader in one
    class Shader {
    private:
        std::string vsPath;
        std::string fsPath;
    public:
        GLuint program = 0;
        
        Shader() : vsPath(""), fsPath("") {}
        Shader(const std::string& vsPath, const std::string& fsPath);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
        Shader(Shader&& other) noexcept;
        Shader& operator=(Shader&& other) noexcept;

        bool valid() const { return program != 0; }
        void use() const { glUseProgram(program); }

        /// Set float value to this shader by his name
        void setFloat(const char* name, float v) const;
        /// Set vec2 value to this shader by his name
        void setVec2(const char* name, float x, float y) const;
        /// Set vec3 value to this shader by his name
        void setVec3(const char* name, float x, float y, float z) const;
        /// Set vec4 value to this shader by his name
        void setVec4(const char* name, float x, float y, float z, float w) const;
        /// Set color (vec4) value to this shader by his name
        void setColor(const char* name, const Color& c) const;

        GLint uniformLocation(const char* name) const;

        // Getters
        inline std::string getShaderVsPath() const { return vsPath; }
        inline std::string getShaderFsPath() const { return fsPath; }
    };

    GLuint compileShader(GLenum type, const char* src);
    GLuint createProgram(const char* vsSrc, const char* fsSrc);

    class Drawable {
    public:
        Shader* shader = nullptr;
        virtual ~Drawable() = default;
        virtual void draw(Window& window) const = 0;

        virtual void addShader(Shader& newShader);
    };

    class Line : public Drawable {
    public:
        Vector2<float> p0, p1;
        Color c;

        Line(const Vector2<float>& p0, const Vector2<float>& p1, const Color& c) 
            : p0(p0), p1(p1), c(c) 
        {}
        void draw(Window& window) const override;
    };

    class Triangle : public Drawable {
    public:
        Vector2<float> v0, v1, v2;
        Color c;

        Triangle(const Vector2<float>& v0, const Vector2<float>& v1,
            const Vector2<float>& v2, const Color& c)
            : v0(v0), v1(v1), v2(v2), c(c) 
        {}
        void draw(Window& window) const override;
    };

    class Rectangle : public Drawable {
    public:
        Vector2<float> v0;
        int width, height;
        Color c;

        Rectangle(const Vector2<float>& v0, const int w, const int h, Color c)
            : v0(v0), width(w), height(h), c(c) 
        {}

        void draw(Window& window) const override;
    };

    class Window {
    public:
        Window() = default;
        Window(unsigned const int w, unsigned const int h);
        Window(unsigned const int w, unsigned const int h, const std::string& title, unsigned int flags);
        ~Window();

        void update();

        void clear();
        void clear(const Color& c);

        void draw(const Drawable& d);

        void display();
        void close();

        bool shouldClose();

        inline int getWidth() const { return width; }
        inline int getHeight() const { return height; }

        inline GLuint getVao() const { return vao; }
        inline GLuint getVbo() const { return vbo; }

        inline Shader& getDefaultShader() { return defaultShader; }
        inline std::string getDefaultVsShader() const { return defaultShader.getShaderVsPath(); }
        inline std::string getDefaultFsShader() const { return defaultShader.getShaderFsPath(); }

        inline float getFrameTime() const { return frameTime; }
        
    private:
        void setFrameStartTime();
        void setFrameEndTime();
        void setFrameTime();

        void initGL();
        void resize();
    private:
        int width, height;
        std::string title;
        unsigned int flags;
        bool isOpen;
        bool glwf;

        GLuint vao = 0;
        GLuint vbo = 0;

        Shader defaultShader;

        ChronoTimePoint frameStartTime;
        ChronoTimePoint frameEndTime;
        float frameTime = 0.0f;

        GLFWwindow* GLFwindow;

        bool textureReady = false;
    };

    namespace colors {
        inline const Color BLACK{ 0, 0, 0, 255 };
        inline const Color WHITE{ 255, 255, 255, 255 };
        inline const Color RED{ 255, 0, 0, 255 };
        inline const Color GREEN{ 0, 255, 0, 255 };
        inline const Color BLUE{ 0, 0, 255, 255 };
        inline const Color GRAY{ 125, 125, 125, 255 };
    }
}