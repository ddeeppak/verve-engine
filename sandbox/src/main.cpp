#include <verve/core/types.h>
#include <verve/core/math.h>
#include <verve/core/log.h>
#include <verve/platform/window.h>
#include <verve/platform/input.h>
#include <verve/renderer/renderer.h>
#include <verve/renderer/shader.h>
#include <cstdio>

using namespace verve;
using namespace verve::math;
using namespace verve::platform;
using namespace verve::renderer;

// Basic vertex shader
static const char* VERT_SRC = R"(
#version 410 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

uniform mat4 uMVP;

out vec3 vColor;

void main() {
    gl_Position = uMVP * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

// Basic fragment shader
static const char* FRAG_SRC = R"(
#version 410 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)";

int main(int /*argc*/, char* /*argv*/[]) {
    log::info("Engine", "Verve Engine v0.1.0 starting...");

    // Create window
    Window window;
    WindowConfig cfg;
    cfg.title = "Verve Engine — Sandbox";
    cfg.width = 1280;
    cfg.height = 720;

    if (!window.init(cfg)) {
        log::error("Engine", "Failed to create window");
        return 1;
    }

    // Init renderer (loads OpenGL functions)
    Renderer renderer;
    if (!renderer.init()) {
        log::error("Engine", "Failed to init renderer");
        return 1;
    }

    renderer.setClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    renderer.enableDepthTest();

    // Resize callback
    window.setResizeCallback([&renderer](int w, int h) {
        renderer.setViewport(0, 0, w, h);
    });
    renderer.setViewport(0, 0, window.width(), window.height());

    // Init input
    InputManager input;
    input.init(window.handle());

    // Compile shader
    Shader shader;
    if (!shader.compile(VERT_SRC, FRAG_SRC)) {
        log::error("Engine", "Shader compilation failed");
        return 1;
    }

    // Triangle vertices: position (3) + color (3)
    float vertices[] = {
        // pos              // color
         0.0f,  0.5f, 0.0f,  1.0f, 0.2f, 0.3f,  // top (red)
        -0.5f, -0.5f, 0.0f,  0.2f, 1.0f, 0.3f,  // bottom-left (green)
         0.5f, -0.5f, 0.0f,  0.2f, 0.3f, 1.0f,  // bottom-right (blue)
    };

    Mesh triangle = createMesh(vertices, 3, nullptr, 0);

    log::info("Engine", "Entering main loop (press ESC to exit)");

    float time = 0.0f;

    // Main loop
    while (!window.shouldClose()) {
        window.pollEvents();
        input.update();

        if (input.isKeyPressed(Key::Escape)) break;

        // Animate rotation
        time += 0.016f;
        Mat4 model = rotate(Mat4::identity(), time, Vec3{0, 0, 1});
        Mat4 view = lookAt(Vec3{0, 0, 2}, Vec3{0, 0, 0}, Vec3{0, 1, 0});
        Mat4 proj = perspective(radians(60.0f), window.aspectRatio(), 0.1f, 100.0f);
        Mat4 mvp = proj * view * model;

        renderer.clear();

        shader.bind();
        shader.setMat4("uMVP", mvp);
        drawMesh(triangle);
        shader.unbind();

        window.swapBuffers();
    }

    // Cleanup
    triangle.destroy();
    shader.destroy();

    log::info("Engine", "Shutting down");
    return 0;
}
