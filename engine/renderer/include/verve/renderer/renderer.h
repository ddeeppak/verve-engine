#pragma once
#include <verve/core/math.h>
#include <verve/renderer/gl_loader.h>

namespace verve::renderer {

class Renderer {
public:
    bool init();

    void setClearColor(float r, float g, float b, float a = 1.0f);
    void clear();
    void setViewport(int x, int y, int width, int height);

    void enableDepthTest();
    void enableBlending();
    void enableCullFace();
};

struct Mesh {
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    GLsizei indexCount = 0;
    GLsizei vertexCount = 0;

    void destroy();
};

Mesh createMesh(const float* vertices, int vertexCount,
                const unsigned int* indices, int indexCount);

void drawMesh(const Mesh& mesh);

} // namespace verve::renderer
