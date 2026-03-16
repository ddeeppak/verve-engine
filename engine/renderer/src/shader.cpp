#include <verve/renderer/shader.h>
#include <verve/core/log.h>

namespace verve::renderer {

static const char* TAG = "Shader";

Shader::~Shader() { destroy(); }

void Shader::destroy() {
    if (program_) {
        gl::glDeleteProgram(program_);
        program_ = 0;
    }
}

bool Shader::compileStage(GLenum type, const std::string& src, GLuint& out) {
    out = gl::glCreateShader(type);
    const char* c = src.c_str();
    gl::glShaderSource(out, 1, &c, nullptr);
    gl::glCompileShader(out);

    GLint ok;
    gl::glGetShaderiv(out, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char info[512];
        gl::glGetShaderInfoLog(out, 512, nullptr, info);
        log::error(TAG, "Compile error (%s): %s",
                   type == GL_VERTEX_SHADER ? "vertex" : "fragment", info);
        gl::glDeleteShader(out);
        out = 0;
        return false;
    }
    return true;
}

bool Shader::compile(const std::string& vertexSrc, const std::string& fragmentSrc) {
    GLuint vert, frag;
    if (!compileStage(GL_VERTEX_SHADER, vertexSrc, vert)) return false;
    if (!compileStage(GL_FRAGMENT_SHADER, fragmentSrc, frag)) {
        gl::glDeleteShader(vert);
        return false;
    }

    program_ = gl::glCreateProgram();
    gl::glAttachShader(program_, vert);
    gl::glAttachShader(program_, frag);
    gl::glLinkProgram(program_);

    GLint ok;
    gl::glGetProgramiv(program_, GL_LINK_STATUS, &ok);
    if (!ok) {
        char info[512];
        gl::glGetProgramInfoLog(program_, 512, nullptr, info);
        log::error(TAG, "Link error: %s", info);
        gl::glDeleteProgram(program_);
        program_ = 0;
    }

    gl::glDeleteShader(vert);
    gl::glDeleteShader(frag);

    if (ok) log::info(TAG, "Shader program %u compiled & linked", program_);
    return ok != 0;
}

void Shader::bind() const { gl::glUseProgram(program_); }
void Shader::unbind() const { gl::glUseProgram(0); }

GLint Shader::loc(const char* name) const {
    return gl::glGetUniformLocation(program_, name);
}

void Shader::setFloat(const char* name, float v) const { gl::glUniform1f(loc(name), v); }
void Shader::setInt(const char* name, int v) const { gl::glUniform1i(loc(name), v); }
void Shader::setVec2(const char* name, const math::Vec2& v) const { gl::glUniform2f(loc(name), v.x, v.y); }
void Shader::setVec3(const char* name, const math::Vec3& v) const { gl::glUniform3f(loc(name), v.x, v.y, v.z); }
void Shader::setVec4(const char* name, const math::Vec4& v) const { gl::glUniform4f(loc(name), v.x, v.y, v.z, v.w); }
void Shader::setMat4(const char* name, const math::Mat4& m) const { gl::glUniformMatrix4fv(loc(name), 1, GL_FALSE, m.data()); }

} // namespace verve::renderer
