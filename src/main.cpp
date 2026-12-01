#include <glm/common.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_projection.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/fwd.hpp>
#include <glm/trigonometric.hpp>
#include <optional>
#include <vector>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>
#include <cstddef>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
// #include <glm/gtc.hpp>
#include "vertex_data.h"

#include "shaders/shader_list.h"

volatile int windowWidth = 1200;
volatile int windowHeight = 1000;


float pitch = 0;
float yaw = 0;

float prev_x = 0;
float prev_y = 0;
double lastTime = 0;

void update(GLFWwindow* window, glm::vec3* cameraPos){
    static bool focused;
    static bool lastPressedESC;
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        if(!lastPressedESC){
            if(focused){
                focused = false;
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            }else{
                glfwSetWindowShouldClose(window, true);
            }
            lastPressedESC = true;
        }
    }else{
        lastPressedESC = false;
    }
    if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS){
        if(!focused){
            focused = true;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
    }

    double time = glfwGetTime();
    double deltaTime = time - lastTime;
    lastTime = time;

    glm::vec3 inputDir = glm::vec3(0,0,0);
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        inputDir.z -= 1; 
    }
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        inputDir.z += 1; 
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        inputDir.x += 1; 
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        inputDir.x -= 1; 
    }
    if(glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        inputDir.y += 1; 
    }
    if(glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS){
        inputDir.y -= 1; 
    }
    glm::quat rotate = glm::quat(glm::vec3(pitch, yaw, 0));
    inputDir = rotate * inputDir;
    *cameraPos += inputDir * (float)deltaTime;
}

void updateFrameBufferSize(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
    windowWidth = width;
    windowHeight = height;
}

#define PI (glm::pi<float>())

void mouse_callback(GLFWwindow* window, double xpos, double ypos){
    float dx, dy;
    dx = xpos - prev_x;
    dy = ypos - prev_y;
    prev_x = xpos;
    prev_y = ypos;
    pitch -= dy * .002;
    pitch = glm::clamp(pitch,-PI * .5f, PI * .5f);
    yaw -= dx * .002;
}

void gameLoop(GLFWwindow *window, VertexData data) {
    glm::vec3 cameraPos = glm::vec3(0,0,4);

    glfwSetCursorPosCallback(window, mouse_callback);
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        update(window, &cameraPos);
        glClearColor(.1, .3, .4, 1);
        glClearDepth(1);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        // glEnable(GL_CULL_FACE);
        glDepthFunc(GL_LEQUAL);
        glCullFace(GL_FRONT);
        glm::mat4 obj2world = glm::mat4(
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,0,1///sin(glfwGetTime()),1
        );
        glm::mat4 world2camera = glm::mat4(
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            -cameraPos.x, -cameraPos.y, -cameraPos.z,1
        );
        glm::quat rotation = glm::quat(glm::vec3(-pitch, 0, 0)) * glm::quat(glm::vec3(0, -yaw, 0));
        
        world2camera = glm::mat4(rotation) * world2camera;
        glm::mat4 camera2clip = 
        glm::perspective(glm::radians(90.0f), (float)windowWidth / (float)windowHeight, 0.1f, 1000.0f);

        auto program = ShaderList::get_instance()->get_program(0);
        program->glUse();
        GLint uniformViewportParams = program->getUniformLocation("viewportParams");
        glUniform4f(uniformViewportParams, windowWidth, windowHeight, 1. / windowWidth,1. / windowHeight);
        GLint uniformObjWorld = program -> getUniformLocation("matObjectToWorld");
        GLint uniformWorldCamera = program -> getUniformLocation("matWorldToCamera");
        GLint uniformCameraClip = program -> getUniformLocation("matCameraToClip");
        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(obj2world));
        glUniformMatrix4fv(uniformWorldCamera, 1, GL_FALSE, glm::value_ptr(world2camera));
        glUniformMatrix4fv(uniformCameraClip, 1, GL_FALSE, glm::value_ptr(camera2clip));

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
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
    };
    // verts.insert(verts.end(), &vertices[0], &vertices[(sizeof(vertices) / sizeof(float))]);
    // std::vector<int> elements = {  // note that we start from 0!
    //     0, 1, 3,   // first triangle
    //     1, 2, 3    // second triangle
    // }; 
    // elements.insert(elements.end(), &elements[0], &elements[(sizeof(elements) / sizeof(int))]);
    std::optional<VertexData> data = VertexData::create_from_vtx_uv(verts);

    if (data) {
        gameLoop(window, *data);
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}