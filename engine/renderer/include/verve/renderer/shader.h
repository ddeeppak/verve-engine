#pragma once
#include <verve/core/math.h>
#include <verve/renderer/gl_loader.h>
#include <string>

namespace verve::renderer {

class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool compile(const std::string& vertexSrc, const std::string& fragmentSrc);
    void destroy();

    void bind() const;
    void unbind() const;

    void setFloat(const char* name, float v) const;
    void setInt(const char* name, int v) const;
    void setVec2(const char* name, const math::Vec2& v) const;
    void setVec3(const char* name, const math::Vec3& v) const;
    void setVec4(const char* name, const math::Vec4& v) const;
    void setMat4(const char* name, const math::Mat4& m) const;

    GLuint id() const { return program_; }

private:
    GLuint program_ = 0;

    GLint loc(const char* name) const;
    static bool compileStage(GLenum type, const std::string& src, GLuint& out);
};

} // namespace verve::renderer
