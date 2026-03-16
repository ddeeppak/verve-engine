#pragma once

// Minimal OpenGL 4.1 Core function loader for Verve Engine.
// We load only the functions we need — no external dependency (no GLAD/GLEW).

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
    #define GLFW_INCLUDE_NONE
    #include <GLFW/glfw3.h>
#else
    #define GLFW_INCLUDE_NONE
    #include <GLFW/glfw3.h>
#endif

#include <cstdint>
#include <cstddef>

// OpenGL type aliases
using GLboolean  = unsigned char;
using GLchar     = char;
using GLint      = int;
using GLuint     = unsigned int;
using GLenum     = unsigned int;
using GLsizei    = int;
using GLfloat    = float;
using GLbitfield = unsigned int;
using GLsizeiptr = std::ptrdiff_t;
using GLintptr   = std::ptrdiff_t;

// OpenGL constants
#define GL_TRUE                  1
#define GL_FALSE                 0
#define GL_NO_ERROR              0
#define GL_COLOR_BUFFER_BIT      0x00004000
#define GL_DEPTH_BUFFER_BIT      0x00000100
#define GL_STENCIL_BUFFER_BIT    0x00000400
#define GL_TRIANGLES             0x0004
#define GL_TRIANGLE_STRIP        0x0005
#define GL_LINES                 0x0001
#define GL_LINE_STRIP            0x0003
#define GL_POINTS                0x0000
#define GL_UNSIGNED_INT          0x1405
#define GL_UNSIGNED_SHORT        0x1403
#define GL_UNSIGNED_BYTE         0x1401
#define GL_FLOAT                 0x1406
#define GL_INT                   0x1404
#define GL_BYTE                  0x1400
#define GL_DEPTH_TEST            0x0B71
#define GL_BLEND                 0x0BE2
#define GL_CULL_FACE             0x0B44
#define GL_BACK                  0x0405
#define GL_FRONT                 0x0404
#define GL_CW                    0x0900
#define GL_CCW                   0x0901
#define GL_SRC_ALPHA             0x0302
#define GL_ONE_MINUS_SRC_ALPHA   0x0303
#define GL_LESS                  0x0201
#define GL_LEQUAL                0x0203
#define GL_ARRAY_BUFFER          0x8892
#define GL_ELEMENT_ARRAY_BUFFER  0x8893
#define GL_STATIC_DRAW           0x88E4
#define GL_DYNAMIC_DRAW          0x88E8
#define GL_VERTEX_SHADER         0x8B31
#define GL_FRAGMENT_SHADER       0x8B30
#define GL_COMPILE_STATUS        0x8B81
#define GL_LINK_STATUS           0x8B82
#define GL_INFO_LOG_LENGTH       0x8B84
#define GL_TEXTURE_2D            0x0DE1
#define GL_TEXTURE0              0x84C0
#define GL_TEXTURE_MIN_FILTER    0x2801
#define GL_TEXTURE_MAG_FILTER    0x2800
#define GL_TEXTURE_WRAP_S        0x2802
#define GL_TEXTURE_WRAP_T        0x2803
#define GL_LINEAR                0x2601
#define GL_NEAREST               0x2600
#define GL_CLAMP_TO_EDGE         0x812F
#define GL_REPEAT                0x2901
#define GL_RGBA                  0x1908
#define GL_RGB                   0x1907
#define GL_RGBA8                 0x8058
#define GL_RGB8                  0x8051
#define GL_FRAMEBUFFER           0x8D40
#define GL_COLOR_ATTACHMENT0     0x8CE0
#define GL_DEPTH_ATTACHMENT      0x8D00
#define GL_RENDERBUFFER          0x8D41
#define GL_FRAMEBUFFER_COMPLETE  0x8CD5
#define GL_VERSION               0x1F02
#define GL_RENDERER              0x1F01
#define GL_VENDOR                0x1F00
#define GL_LINEAR_MIPMAP_LINEAR  0x2703

namespace verve::gl {

// Function pointer types
using PFNGLCLEARCOLORPROC         = void(*)(GLfloat, GLfloat, GLfloat, GLfloat);
using PFNGLCLEARPROC              = void(*)(GLbitfield);
using PFNGLVIEWPORTPROC           = void(*)(GLint, GLint, GLsizei, GLsizei);
using PFNGLENABLEPROC             = void(*)(GLenum);
using PFNGLDISABLEPROC            = void(*)(GLenum);
using PFNGLBLENDFUNCPROC          = void(*)(GLenum, GLenum);
using PFNGLDEPTHFUNCPROC          = void(*)(GLenum);
using PFNGLCULLFACEPROC           = void(*)(GLenum);
using PFNGLFRONTFACEPROC          = void(*)(GLenum);
using PFNGLGETSTRINGPROC          = const GLchar*(*)(GLenum);
using PFNGLDRAWARRAYSPROC         = void(*)(GLenum, GLint, GLsizei);
using PFNGLDRAWELEMENTSPROC       = void(*)(GLenum, GLsizei, GLenum, const void*);
using PFNGLGETERRORPROC           = GLenum(*)();

// Buffer / VAO
using PFNGLGENBUFFERSPROC         = void(*)(GLsizei, GLuint*);
using PFNGLDELETEBUFFERSPROC      = void(*)(GLsizei, const GLuint*);
using PFNGLBINDBUFFERPROC         = void(*)(GLenum, GLuint);
using PFNGLBUFFERDATAPROC         = void(*)(GLenum, GLsizeiptr, const void*, GLenum);
using PFNGLGENVERTEXARRAYSPROC    = void(*)(GLsizei, GLuint*);
using PFNGLDELETEVERTEXARRAYSPROC = void(*)(GLsizei, const GLuint*);
using PFNGLBINDVERTEXARRAYPROC    = void(*)(GLuint);
using PFNGLENABLEVERTEXATTRIBARRAYPROC  = void(*)(GLuint);
using PFNGLVERTEXATTRIBPOINTERPROC     = void(*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);

// Shader / Program
using PFNGLCREATESHADERPROC       = GLuint(*)(GLenum);
using PFNGLDELETESHADERPROC       = void(*)(GLuint);
using PFNGLSHADERSOURCEPROC       = void(*)(GLuint, GLsizei, const GLchar**, const GLint*);
using PFNGLCOMPILESHADERPROC      = void(*)(GLuint);
using PFNGLGETSHADERIVPROC        = void(*)(GLuint, GLenum, GLint*);
using PFNGLGETSHADERINFOLOGPROC   = void(*)(GLuint, GLsizei, GLsizei*, GLchar*);
using PFNGLCREATEPROGRAMPROC      = GLuint(*)();
using PFNGLDELETEPROGRAMPROC      = void(*)(GLuint);
using PFNGLATTACHSHADERPROC       = void(*)(GLuint, GLuint);
using PFNGLLINKPROGRAMPROC        = void(*)(GLuint);
using PFNGLUSEPROGRAMPROC         = void(*)(GLuint);
using PFNGLGETPROGRAMIVPROC       = void(*)(GLuint, GLenum, GLint*);
using PFNGLGETPROGRAMINFOLOGPROC  = void(*)(GLuint, GLsizei, GLsizei*, GLchar*);
using PFNGLGETUNIFORMLOCATIONPROC = GLint(*)(GLuint, const GLchar*);
using PFNGLUNIFORM1FPROC          = void(*)(GLint, GLfloat);
using PFNGLUNIFORM1IPROC          = void(*)(GLint, GLint);
using PFNGLUNIFORM2FPROC          = void(*)(GLint, GLfloat, GLfloat);
using PFNGLUNIFORM3FPROC          = void(*)(GLint, GLfloat, GLfloat, GLfloat);
using PFNGLUNIFORM4FPROC          = void(*)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
using PFNGLUNIFORMMATRIX4FVPROC   = void(*)(GLint, GLsizei, GLboolean, const GLfloat*);

// Texture
using PFNGLGENTEXTURESPROC        = void(*)(GLsizei, GLuint*);
using PFNGLDELETETEXTURESPROC     = void(*)(GLsizei, const GLuint*);
using PFNGLBINDTEXTUREPROC        = void(*)(GLenum, GLuint);
using PFNGLTEXIMAGE2DPROC         = void(*)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
using PFNGLTEXPARAMETERIPROC      = void(*)(GLenum, GLenum, GLint);
using PFNGLACTIVETEXTUREPROC      = void(*)(GLenum);
using PFNGLGENERATEMIPMAPPROC     = void(*)(GLenum);

// Global function pointers
extern PFNGLCLEARCOLORPROC         glClearColor;
extern PFNGLCLEARPROC              glClear;
extern PFNGLVIEWPORTPROC           glViewport;
extern PFNGLENABLEPROC             glEnable;
extern PFNGLDISABLEPROC            glDisable;
extern PFNGLBLENDFUNCPROC          glBlendFunc;
extern PFNGLDEPTHFUNCPROC          glDepthFunc;
extern PFNGLCULLFACEPROC           glCullFace;
extern PFNGLFRONTFACEPROC          glFrontFace;
extern PFNGLGETSTRINGPROC          glGetString;
extern PFNGLDRAWARRAYSPROC         glDrawArrays;
extern PFNGLDRAWELEMENTSPROC       glDrawElements;
extern PFNGLGETERRORPROC           glGetError;

extern PFNGLGENBUFFERSPROC         glGenBuffers;
extern PFNGLDELETEBUFFERSPROC      glDeleteBuffers;
extern PFNGLBINDBUFFERPROC         glBindBuffer;
extern PFNGLBUFFERDATAPROC         glBufferData;
extern PFNGLGENVERTEXARRAYSPROC    glGenVertexArrays;
extern PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays;
extern PFNGLBINDVERTEXARRAYPROC    glBindVertexArray;
extern PFNGLENABLEVERTEXATTRIBARRAYPROC  glEnableVertexAttribArray;
extern PFNGLVERTEXATTRIBPOINTERPROC     glVertexAttribPointer;

extern PFNGLCREATESHADERPROC       glCreateShader;
extern PFNGLDELETESHADERPROC       glDeleteShader;
extern PFNGLSHADERSOURCEPROC       glShaderSource;
extern PFNGLCOMPILESHADERPROC      glCompileShader;
extern PFNGLGETSHADERIVPROC        glGetShaderiv;
extern PFNGLGETSHADERINFOLOGPROC   glGetShaderInfoLog;
extern PFNGLCREATEPROGRAMPROC      glCreateProgram;
extern PFNGLDELETEPROGRAMPROC      glDeleteProgram;
extern PFNGLATTACHSHADERPROC       glAttachShader;
extern PFNGLLINKPROGRAMPROC        glLinkProgram;
extern PFNGLUSEPROGRAMPROC         glUseProgram;
extern PFNGLGETPROGRAMIVPROC       glGetProgramiv;
extern PFNGLGETPROGRAMINFOLOGPROC  glGetProgramInfoLog;
extern PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation;
extern PFNGLUNIFORM1FPROC          glUniform1f;
extern PFNGLUNIFORM1IPROC          glUniform1i;
extern PFNGLUNIFORM2FPROC          glUniform2f;
extern PFNGLUNIFORM3FPROC          glUniform3f;
extern PFNGLUNIFORM4FPROC          glUniform4f;
extern PFNGLUNIFORMMATRIX4FVPROC   glUniformMatrix4fv;

extern PFNGLGENTEXTURESPROC        glGenTextures;
extern PFNGLDELETETEXTURESPROC     glDeleteTextures;
extern PFNGLBINDTEXTUREPROC        glBindTexture;
extern PFNGLTEXIMAGE2DPROC         glTexImage2D;
extern PFNGLTEXPARAMETERIPROC      glTexParameteri;
extern PFNGLACTIVETEXTUREPROC      glActiveTexture;
extern PFNGLGENERATEMIPMAPPROC     glGenerateMipmap;

// Load all GL functions. Call AFTER making an OpenGL context current.
bool loadGL();

} // namespace verve::gl
