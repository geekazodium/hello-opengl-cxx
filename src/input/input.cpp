#include "input.hpp"
#include <GLFW/glfw3.h>
#include <glm/common.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/ext/vector_bool2_precision.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float2_precision.hpp>
#include <iostream>

namespace InputInstance{
    Input* ptr = nullptr;
}

void Input::init_instance(GLFWwindow* window){
    InputInstance::ptr = new Input(window);
    glfwSetCursorPosCallback(window, Input::mouse_callback);
}

void Input::uninit_instance(){
    delete InputInstance::ptr;
}

Input::Input(GLFWwindow* window): last_mouse_pos(0),mouse_pos(0),window(window){
    std::cout << "input initialized\n" << "window: " << window << std::endl;
}

void Input::mouse_callback(GLFWwindow* window, double xpos, double ypos){
    if(!InputInstance::ptr){
        return;
    }
    InputInstance::ptr -> mouse_pos = glm::highp_vec2(xpos, ypos);
}

void Input::poll(){
    if(!InputInstance::ptr){
        return;
    }
    InputInstance::ptr -> last_mouse_pos = InputInstance::ptr -> mouse_pos;
    glfwPollEvents();

}

glm::highp_vec2 Input::get_delta_mouse(){
    if(!InputInstance::ptr){
        return glm::highp_vec2(0);
    }
    return InputInstance::ptr -> mouse_pos - InputInstance::ptr -> last_mouse_pos;
}