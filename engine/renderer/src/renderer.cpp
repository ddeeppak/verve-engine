#include <verve/renderer/renderer.h>
#include <verve/core/log.h>

namespace verve::renderer {

static const char* TAG = "Renderer";

bool Renderer::init() {
    if (!gl::loadGL()) {
        log::error(TAG, "Failed to load OpenGL functions");
        return false;
    }
    return true;
}

void Renderer::setClearColor(float r, float g, float b, float a) {
    gl::glClearColor(r, g, b, a);
}

void Renderer::clear() {
    gl::glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::setViewport(int x, int y, int width, int height) {
    gl::glViewport(x, y, width, height);
}

void Renderer::enableDepthTest() {
    gl::glEnable(GL_DEPTH_TEST);
    gl::glDepthFunc(GL_LESS);
}

void Renderer::enableBlending() {
    gl::glEnable(GL_BLEND);
    gl::glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::enableCullFace() {
    gl::glEnable(GL_CULL_FACE);
    gl::glCullFace(GL_BACK);
    gl::glFrontFace(GL_CCW);
}

// ── Mesh ───────────────────────────────────────────────────────────────────

void Mesh::destroy() {
    if (ebo) { gl::glDeleteBuffers(1, &ebo); ebo = 0; }
    if (vbo) { gl::glDeleteBuffers(1, &vbo); vbo = 0; }
    if (vao) { gl::glDeleteVertexArrays(1, &vao); vao = 0; }
}

Mesh createMesh(const float* vertices, int vertexCount,
                const unsigned int* indices, int indexCount) {
    Mesh mesh;
    mesh.vertexCount = vertexCount;
    mesh.indexCount = indexCount;

    gl::glGenVertexArrays(1, &mesh.vao);
    gl::glBindVertexArray(mesh.vao);

    // Vertex buffer (interleaved: pos3 + color3 = 6 floats per vertex)
    gl::glGenBuffers(1, &mesh.vbo);
    gl::glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    gl::glBufferData(GL_ARRAY_BUFFER, vertexCount * 6 * sizeof(float), vertices, GL_STATIC_DRAW);

    // Position attribute (location 0)
    gl::glEnableVertexAttribArray(0);
    gl::glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

    // Color attribute (location 1)
    gl::glEnableVertexAttribArray(1);
    gl::glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    // Index buffer
    if (indices && indexCount > 0) {
        gl::glGenBuffers(1, &mesh.ebo);
        gl::glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
        gl::glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);
    }

    gl::glBindVertexArray(0);
    return mesh;
}

void drawMesh(const Mesh& mesh) {
    gl::glBindVertexArray(mesh.vao);
    if (mesh.ebo) {
        gl::glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
    } else {
        gl::glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    }
    gl::glBindVertexArray(0);
}

} // namespace verve::renderer
