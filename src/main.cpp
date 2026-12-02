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

GLuint renderOutlineTex;
GLuint depthBufferObject;
GLuint outlineFrameBuffer;
GLuint renderAlbedoTex;
GLuint albedoFrameBuffer;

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

void update_rendertex_sizes() {
    glGenTextures(1, &renderOutlineTex);
    glBindTexture(GL_TEXTURE_2D, renderOutlineTex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB,
                GL_UNSIGNED_BYTE, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

    // GLuint rbo;
    glGenRenderbuffers(1, &depthBufferObject);

    glBindRenderbuffer(GL_RENDERBUFFER, depthBufferObject);

    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, windowWidth,
                            windowHeight);

    // GLuint outlineFrameBuffer;
    glGenFramebuffers(1, &outlineFrameBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, outlineFrameBuffer);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                            renderOutlineTex, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                                GL_RENDERBUFFER, depthBufferObject);

    // GLuint renderAlbedoTex;
    glGenTextures(1, &renderAlbedoTex);
    glBindTexture(GL_TEXTURE_2D, renderAlbedoTex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, windowWidth, windowHeight, 0, GL_RGB,
                GL_UNSIGNED_BYTE, 0);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);

    // GLuint albedoFrameBuffer;
    glGenFramebuffers(1, &albedoFrameBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, albedoFrameBuffer);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                            renderAlbedoTex, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                                GL_RENDERBUFFER, depthBufferObject);
}

void delete_rendertex() {
    glDeleteFramebuffers(1, &albedoFrameBuffer);
    glDeleteFramebuffers(1, &outlineFrameBuffer);
    glDeleteRenderbuffers(1, &depthBufferObject);
    glDeleteTextures(1, &renderAlbedoTex);
    glDeleteTextures(1, &renderOutlineTex);
}

void updateFrameBufferSize(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
    windowWidth = width;
    windowHeight = height;
    delete_rendertex();
    update_rendertex_sizes();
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

void gameLoop(GLFWwindow *window, VertexData *cubeData, VertexData *quadData) {

    update_rendertex_sizes();

    while (!glfwWindowShouldClose(window)) {
        Input::poll();
        update(window, &cameraPos);

        glm::mat4 world2camera, camera2clip;
        yaw_pitch.y -= Input::get_delta_mouse().y * .002;
        yaw_pitch.y = glm::clamp(yaw_pitch.y, -PI * .5f, PI * .5f);
        yaw_pitch.x -= Input::get_delta_mouse().x * .002;
        setup_camera(&world2camera, &camera2clip);

        glBindFramebuffer(GL_FRAMEBUFFER, albedoFrameBuffer);
        glClearColor(.1, .3, .4, 1);
        glClearDepth(1);
        glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

        glDisable(GL_BLEND);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glm::mat4 obj2world = glm::mat4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0,
                                        sin(glfwGetTime()), 1);

        auto program = ShaderList::get_instance()->get_program(0);
        program->glUse();
        GLint uniformViewportParams = program->getUniformLocation("viewportParams");
        glUniform4f(uniformViewportParams, windowWidth, windowHeight,
                    1. / windowWidth, 1. / windowHeight);
        GLint uniformObjWorld = program->getUniformLocation("matObjectToWorld");
        GLint uniformWorldCamera = program->getUniformLocation("matWorldToCamera");
        GLint uniformCameraClip = program->getUniformLocation("matCameraToClip");
        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(obj2world));
        glUniformMatrix4fv(uniformWorldCamera, 1, GL_FALSE,
                            glm::value_ptr(world2camera));
        glUniformMatrix4fv(uniformCameraClip, 1, GL_FALSE,
                            glm::value_ptr(camera2clip));

        cubeData->glDraw();

        glBindFramebuffer(GL_FRAMEBUFFER, outlineFrameBuffer);

        glClearColor(1, 1, 1, 0);
        glClear(GL_COLOR_BUFFER_BIT);

        program = ShaderList::get_instance()->get_program(1);
        program->glUse();
        uniformViewportParams = program->getUniformLocation("viewportParams");
        glUniform4f(uniformViewportParams, windowWidth, windowHeight,
                    1. / windowWidth, 1. / windowHeight);
        uniformObjWorld = program->getUniformLocation("matObjectToWorld");
        uniformWorldCamera = program->getUniformLocation("matWorldToCamera");
        uniformCameraClip = program->getUniformLocation("matCameraToClip");
        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(obj2world));
        glUniformMatrix4fv(uniformWorldCamera, 1, GL_FALSE,
                            glm::value_ptr(world2camera));
        glUniformMatrix4fv(uniformCameraClip, 1, GL_FALSE,
                            glm::value_ptr(camera2clip));

        // glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(mat));

        glCullFace(GL_FRONT);

        cubeData->glDraw();

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glDisable(GL_CULL_FACE);
        glDisable(GL_DEPTH_TEST);
        // glEnable(GL_BLEND);
        // glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

        program = ShaderList::get_instance()->get_program(2);
        program->glUse();
        uniformViewportParams = program->getUniformLocation("viewportParams");
        glUniform4f(uniformViewportParams, windowWidth, windowHeight,
                    1. / windowWidth, 1. / windowHeight);
        uniformObjWorld = program->getUniformLocation("matObjectToWorld");
        uniformWorldCamera = program->getUniformLocation("matWorldToCamera");
        uniformCameraClip = program->getUniformLocation("matCameraToClip");
        glUniformMatrix4fv(uniformObjWorld, 1, GL_FALSE, glm::value_ptr(obj2world));
        glUniformMatrix4fv(uniformWorldCamera, 1, GL_FALSE,
                            glm::value_ptr(world2camera));
        glUniformMatrix4fv(uniformCameraClip, 1, GL_FALSE,
                            glm::value_ptr(camera2clip));
        GLint screenTexUniform = program->getUniformLocation("screenTex");
        GLint outlineTexUniform = program->getUniformLocation("outlineTex");
        glUniform1i(screenTexUniform, 0);
        glUniform1i(outlineTexUniform, 1);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, renderAlbedoTex);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, renderOutlineTex);

        quadData->glDraw();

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
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,

         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f,0.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,

        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f,0.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,0.0f, 0.0f, 0.0f
    };

    constexpr size_t vertex_size = 5 + 3;
    constexpr size_t primative_size = 3;
    // generate vertex normals
    for(size_t i = 0; i < verts.size(); i += vertex_size){
        float* point = &verts.at(i);
        glm::vec3 vec = glm::vec3(
            point[0],
            point[1],
            point[2]
        );
        vec /= vec.length();
        point[5] = vec.x;
        point[6] = vec.y;
        point[7] = vec.z;
    }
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
    VertexData* cubeData = VertexData::create_from_vtx_uv_norm(verts);

    std::vector<float> quadVerts ={
        0,0,0,0,0,
        1,0,0,1,0,
        0,1,0,0,1,

        0,1,0,0,1,
        1,0,0,1,0,
        1,1,0,1,1
    };

    VertexData* quadData = VertexData::create_from_vtx_uv(quadVerts);

    if (cubeData) {
        gameLoop(window, cubeData, quadData);
    }
    Input::uninit_instance();

    delete_rendertex();

    delete quadData;
    delete cubeData;

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}