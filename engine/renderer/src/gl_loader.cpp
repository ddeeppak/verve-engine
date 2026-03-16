#include <verve/renderer/gl_loader.h>
#include <verve/core/log.h>

namespace verve::gl {

// Define all function pointers
PFNGLCLEARCOLORPROC         glClearColor         = nullptr;
PFNGLCLEARPROC              glClear              = nullptr;
PFNGLVIEWPORTPROC           glViewport           = nullptr;
PFNGLENABLEPROC             glEnable             = nullptr;
PFNGLDISABLEPROC            glDisable            = nullptr;
PFNGLBLENDFUNCPROC          glBlendFunc          = nullptr;
PFNGLDEPTHFUNCPROC          glDepthFunc          = nullptr;
PFNGLCULLFACEPROC           glCullFace           = nullptr;
PFNGLFRONTFACEPROC          glFrontFace          = nullptr;
PFNGLGETSTRINGPROC          glGetString          = nullptr;
PFNGLDRAWARRAYSPROC         glDrawArrays         = nullptr;
PFNGLDRAWELEMENTSPROC       glDrawElements       = nullptr;
PFNGLGETERRORPROC           glGetError           = nullptr;

PFNGLGENBUFFERSPROC         glGenBuffers         = nullptr;
PFNGLDELETEBUFFERSPROC      glDeleteBuffers      = nullptr;
PFNGLBINDBUFFERPROC         glBindBuffer         = nullptr;
PFNGLBUFFERDATAPROC         glBufferData         = nullptr;
PFNGLGENVERTEXARRAYSPROC    glGenVertexArrays    = nullptr;
PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays = nullptr;
PFNGLBINDVERTEXARRAYPROC    glBindVertexArray    = nullptr;
PFNGLENABLEVERTEXATTRIBARRAYPROC  glEnableVertexAttribArray = nullptr;
PFNGLVERTEXATTRIBPOINTERPROC     glVertexAttribPointer     = nullptr;

PFNGLCREATESHADERPROC       glCreateShader       = nullptr;
PFNGLDELETESHADERPROC       glDeleteShader       = nullptr;
PFNGLSHADERSOURCEPROC       glShaderSource       = nullptr;
PFNGLCOMPILESHADERPROC      glCompileShader      = nullptr;
PFNGLGETSHADERIVPROC        glGetShaderiv        = nullptr;
PFNGLGETSHADERINFOLOGPROC   glGetShaderInfoLog   = nullptr;
PFNGLCREATEPROGRAMPROC      glCreateProgram      = nullptr;
PFNGLDELETEPROGRAMPROC      glDeleteProgram      = nullptr;
PFNGLATTACHSHADERPROC       glAttachShader       = nullptr;
PFNGLLINKPROGRAMPROC        glLinkProgram        = nullptr;
PFNGLUSEPROGRAMPROC         glUseProgram         = nullptr;
PFNGLGETPROGRAMIVPROC       glGetProgramiv       = nullptr;
PFNGLGETPROGRAMINFOLOGPROC  glGetProgramInfoLog  = nullptr;
PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation = nullptr;
PFNGLUNIFORM1FPROC          glUniform1f          = nullptr;
PFNGLUNIFORM1IPROC          glUniform1i          = nullptr;
PFNGLUNIFORM2FPROC          glUniform2f          = nullptr;
PFNGLUNIFORM3FPROC          glUniform3f          = nullptr;
PFNGLUNIFORM4FPROC          glUniform4f          = nullptr;
PFNGLUNIFORMMATRIX4FVPROC   glUniformMatrix4fv   = nullptr;

PFNGLGENTEXTURESPROC        glGenTextures        = nullptr;
PFNGLDELETETEXTURESPROC     glDeleteTextures     = nullptr;
PFNGLBINDTEXTUREPROC        glBindTexture        = nullptr;
PFNGLTEXIMAGE2DPROC         glTexImage2D         = nullptr;
PFNGLTEXPARAMETERIPROC      glTexParameteri      = nullptr;
PFNGLACTIVETEXTUREPROC      glActiveTexture      = nullptr;
PFNGLGENERATEMIPMAPPROC     glGenerateMipmap     = nullptr;

static const char* TAG = "GL";

template<typename T>
static bool load(T& ptr, const char* name) {
    ptr = reinterpret_cast<T>(glfwGetProcAddress(name));
    if (!ptr) {
        log::error(TAG, "Failed to load GL function: %s", name);
        return false;
    }
    return true;
}

bool loadGL() {
    bool ok = true;
    #define LOAD(fn) ok = load(fn, #fn) && ok

    LOAD(glClearColor);
    LOAD(glClear);
    LOAD(glViewport);
    LOAD(glEnable);
    LOAD(glDisable);
    LOAD(glBlendFunc);
    LOAD(glDepthFunc);
    LOAD(glCullFace);
    LOAD(glFrontFace);
    LOAD(glGetString);
    LOAD(glDrawArrays);
    LOAD(glDrawElements);
    LOAD(glGetError);

    LOAD(glGenBuffers);
    LOAD(glDeleteBuffers);
    LOAD(glBindBuffer);
    LOAD(glBufferData);
    LOAD(glGenVertexArrays);
    LOAD(glDeleteVertexArrays);
    LOAD(glBindVertexArray);
    LOAD(glEnableVertexAttribArray);
    LOAD(glVertexAttribPointer);

    LOAD(glCreateShader);
    LOAD(glDeleteShader);
    LOAD(glShaderSource);
    LOAD(glCompileShader);
    LOAD(glGetShaderiv);
    LOAD(glGetShaderInfoLog);
    LOAD(glCreateProgram);
    LOAD(glDeleteProgram);
    LOAD(glAttachShader);
    LOAD(glLinkProgram);
    LOAD(glUseProgram);
    LOAD(glGetProgramiv);
    LOAD(glGetProgramInfoLog);
    LOAD(glGetUniformLocation);
    LOAD(glUniform1f);
    LOAD(glUniform1i);
    LOAD(glUniform2f);
    LOAD(glUniform3f);
    LOAD(glUniform4f);
    LOAD(glUniformMatrix4fv);

    LOAD(glGenTextures);
    LOAD(glDeleteTextures);
    LOAD(glBindTexture);
    LOAD(glTexImage2D);
    LOAD(glTexParameteri);
    LOAD(glActiveTexture);
    LOAD(glGenerateMipmap);

    #undef LOAD

    if (ok) {
        log::info(TAG, "OpenGL loaded: %s", glGetString(GL_VERSION));
        log::info(TAG, "Renderer: %s", glGetString(GL_RENDERER));
        log::info(TAG, "Vendor: %s", glGetString(GL_VENDOR));
    }

    return ok;
}

} // namespace verve::gl
