#include <iostream>
#include <vector>
#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "shader.h"

void framebuffer_resized(GLFWwindow* window, int width, int height);

int main() {
    if (glfwInit() == GLFW_FALSE) {
        throw std::runtime_error("[GLFW] Failed to initialise");
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    auto window = glfwCreateWindow(800, 600, "OpenGL Demo", nullptr, nullptr);
    if (window == nullptr) {
        throw std::runtime_error("[GLFW] Failed to create window");
    }

    std::cout << "[GLFW] Window created" << std::endl;

    glfwMakeContextCurrent(window);

    glfwSwapInterval(0);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        throw std::runtime_error("[GLFW] Failed to initialise GLAD");
    }

    std::cout << "[GLFW] OpenGL initialised" << std::endl;

    glfwSetFramebufferSizeCallback(window, framebuffer_resized);

    glViewport(0, 0, 800, 600);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    unsigned int vao;

    glGenVertexArrays(1, &vao);

    Shader shader = Shader("../runtime/shaders/shader.vert", "../runtime/shaders/shader.frag");

    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, GLFW_TRUE);
        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT);

        shader.bind();
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwPollEvents(); // Fixes a segmentation fault caused by the libEGL_nvidia driver on Wayland
    glfwTerminate();

    return 0;
}

void framebuffer_resized(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}
