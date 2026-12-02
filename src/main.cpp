#include <algorithm>
#include <glm/common.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_projection.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/vector_float2_precision.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float3_precision.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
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

#include <glm/gtx/string_cast.hpp>
#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "vertex_data.hpp"
#include "input/input.hpp"
#include "shaders/shader_list.hpp"

int windowWidth = 1200;
int windowHeight = 1000;

glm::highp_vec2 yaw_pitch = glm::highp_vec2(0,0);

glm::vec3 cameraPos = glm::vec3(0,0,4);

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
    glm::quat rotate = glm::quat(glm::vec3(yaw_pitch.y, yaw_pitch.x, 0));
    inputDir = rotate * inputDir;
    *cameraPos += inputDir * (float)deltaTime;
}

void updateFrameBufferSize(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
    windowWidth = width;
    windowHeight = height;
}

void setup_camera(glm::mat4* world2camera, glm::mat4* camera2clip){
    glm::mat4 cameraPosTransform = glm::mat4(
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        -cameraPos.x, -cameraPos.y, -cameraPos.z,1
    );
    glm::quat rotation = 
        glm::quat(glm::vec3(-yaw_pitch.y, 0, 0)) * 
        glm::quat(glm::vec3(0, -yaw_pitch.x, 0));
    
    *world2camera = glm::mat4(rotation) * cameraPosTransform;
    *camera2clip = glm::perspective(
        glm::radians(90.0f), 
        (float)windowWidth / (float)windowHeight, 
        0.05f, 
        1000.0f
    );
}

#define PI (glm::pi<float>())

void gameLoop(GLFWwindow *window, VertexData* data) {

    while (!glfwWindowShouldClose(window)) {
        Input::poll();
        update(window, &cameraPos);
        
        glm::mat4 world2camera, camera2clip;
        yaw_pitch.y -= Input::get_delta_mouse().y * .002;
        yaw_pitch.y = glm::clamp(yaw_pitch.y,-PI * .5f, PI * .5f);
        yaw_pitch.x -= Input::get_delta_mouse().x * .002;
        setup_camera(&world2camera, &camera2clip);
        
        glClearColor(.1, .3, .4, 1);
        glClearDepth(1);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glm::mat4 obj2world = glm::mat4(
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,sin(glfwGetTime()),1
        );

        
        auto program = ShaderList::get_instance() ->get_program(0);
        program->glUse();
        GLint uniformViewportParams = program->getUniformLocation("viewportParams");
        glUniform4f(uniformViewportParams, windowWidth, windowHeight, 1. / windowWidth,1. / windowHeight);
        GLint uniformObjWorld = program -> getUniformLocation("matObjectToWorld");
        GLint uniformWorldCamera = program -> getUniformLocation("matWorldToCamera");
        GLint uniformCameraClip = program -> getUniformLocation("matCameraToClip");
        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(obj2world));
        glUniformMatrix4fv(uniformWorldCamera, 1, GL_FALSE, glm::value_ptr(world2camera));
        glUniformMatrix4fv(uniformCameraClip, 1, GL_FALSE, glm::value_ptr(camera2clip));

        data->glDraw();

        glm::mat4 mat = glm::mat4(15);
        mat[3].w = 1.0f;

        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(mat));

        glCullFace(GL_FRONT);

        data->glDraw();

        glfwSwapBuffers(window);
    }
}

void swap_verticies(float* a, float* b, size_t vertex_size){
    for(size_t v = 0; v < vertex_size; v++){
        float tmp = *a;
        *a = *b;
        *b = tmp;
        b ++;
        a ++;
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

    Input::init_instance(window);
    ShaderList::get_instance();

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

    const size_t vertex_size = 5;
    const size_t primative_size = 3;
    for(size_t i = 0; i < verts.size(); i += vertex_size * primative_size){
        float* pointA = &verts.at(i);
        float* pointB = &verts.at(i + vertex_size);
        float* pointC = &verts.at(i + vertex_size * 2);
        glm::vec3 sideB = glm::vec3(
            pointB[0] - pointA[0], 
            pointB[1] - pointA[1], 
            pointB[2] - pointA[2]
        );
        glm::vec3 sideC = glm::vec3(
            pointC[0] - pointA[0], 
            pointC[1] - pointA[1], 
            pointC[2] - pointA[2]
        );
        glm::vec3 normal = glm::cross(sideB, sideC);
        float dot = glm::dot(normal, glm::vec3(pointA[0], pointA[1], pointA[2]));
        if(dot < 0){
            swap_verticies(pointB, pointC, vertex_size);
        }
    }

    VertexData* data = VertexData::create_from_vtx_uv(verts);

    if (data) {
        gameLoop(window, data);
    }
    Input::uninit_instance();

    delete data;

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}