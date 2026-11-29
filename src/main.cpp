#include <optional>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>
#include "shaders/shader.h"
#include <cstddef>
#include <iostream>

#include "shaders/orange_tri_frag.gen.hpp"
#include "shaders/orange_tri_vert.gen.hpp"
#include "shaders/error_frag.gen.hpp"
#include "shaders/error_vert.gen.hpp"

static const float vertices[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
};
static const unsigned int indices[] = {  // note that we start from 0!
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
}; 


static volatile int windowWidth = 600;
static volatile int windowHeight = 600;

void update(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
}

void updateFrameBufferSize(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
    windowWidth = width;
    windowHeight = height;
}

void gameLoop(GLFWwindow *window, GLuint triangleVAO, ShaderProgram errorProgram) {
    std::optional<ShaderProgram> program = ShaderProgram::createFromSource(orange_tri_vert, orange_tri_frag);
    
    GLuint uniformViewportParams;
    if(program){
        uniformViewportParams = program -> getUniformLocation("viewportParams");
    }
    
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        update(window);
        glClearColor(.1, .3, .4, 1);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

        if(program){
            program -> glUse();
            glUniform4f(uniformViewportParams, windowWidth, windowHeight, 1. / windowWidth,1. / windowHeight);
        }else{
            errorProgram.glUse();
        }
        glBindVertexArray(triangleVAO);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }
}
int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    GLFWwindow *window =
        glfwCreateWindow(windowWidth, windowHeight, "what", NULL, NULL);

    if (window == NULL) {
        std::cout << "failed to initialize window" << std::endl;
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, updateFrameBufferSize);

    GLuint triangleVAO;
    glGenVertexArrays(1, &triangleVAO);

    GLuint triangleVBO;
    glGenBuffers(1, &triangleVBO);

    GLuint triangleEBO;
    glGenBuffers(1, &triangleEBO);

    glBindVertexArray(triangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, triangleEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    GLuint tmp;
    glGenVertexArrays(1, &tmp);
    glBindVertexArray(tmp);
    std::optional<ShaderProgram> errorProgram =
        ShaderProgram::createFromSource(error_vert, error_frag);
    if (errorProgram) {
        gameLoop(window, triangleVAO, *errorProgram);
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}