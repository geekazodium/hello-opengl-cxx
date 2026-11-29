#include <optional>
#include <vector>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>
#include "shaders/shader.h"
#include <cstddef>
#include <iostream>

#include "vertex_data.h"

#include "shaders/error_frag.gen.hpp"
#include "shaders/error_vert.gen.hpp"
#include "shaders/orange_tri_frag.gen.hpp"
#include "shaders/orange_tri_vert.gen.hpp"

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

void gameLoop(GLFWwindow *window, VertexData data, ShaderProgram errorProgram) {
    std::optional<ShaderProgram> program = ShaderProgram::create_from_source(orange_tri_vert, orange_tri_frag);
    
    GLuint uniformViewportParams;
    if(program){
        uniformViewportParams = program -> getUniformLocation("viewportParams");
    }
    // std::optional<ShaderProgram> backface = ShaderProgram::create_from_source()
    
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        update(window);
        glClearColor(.1, .3, .4, 1);
        glClearDepth(1);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glDepthFunc(GL_LEQUAL);
        glCullFace(GL_FRONT);
        
        if(program){
            program -> glUse();
            glUniform4f(uniformViewportParams, windowWidth, windowHeight, 1. / windowWidth,1. / windowHeight);
        }else{
            errorProgram.glUse();
        }
        data.glDraw();
        errorProgram.glUse();
        data.glDraw();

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

    std::vector<float> verts = {
        0.5f,  0.5f, .5f,  // top right
        0.5f, -0.5f, .5f,  // bottom right
        -0.5f, -0.5f, .5f,  // bottom left
        -0.5f,  0.5f, .5f   // top left 
    };
    // verts.insert(verts.end(), &vertices[0], &vertices[(sizeof(vertices) / sizeof(float))]);
    std::vector<int> elements = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    }; 
    // elements.insert(elements.end(), &elements[0], &elements[(sizeof(elements) / sizeof(int))]);
    std::optional<VertexData> data = VertexData::createFromSource(verts, 3, elements);

    std::optional<ShaderProgram> error_shader = ShaderProgram::create_from_source(error_vert, error_frag);

    if (data && error_shader) {
        gameLoop(window, *data, *error_shader);
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}