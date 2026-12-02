#include "input.hpp"
#include <GLFW/glfw3.h>
#include <glm/common.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/ext/vector_bool2_precision.hpp>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float2_precision.hpp>
#include <iostream>

Input* Input::instance_ptr = nullptr;

void Input::init_instance(GLFWwindow* window){
    instance_ptr = new Input(window);
    glfwSetCursorPosCallback(window, Input::mouse_callback);
}

void Input::uninit_instance(){
    delete instance_ptr;
}

Input::Input(GLFWwindow* window): last_mouse_pos(0),mouse_pos(0),window(window){
    std::cout << "input initialized\n" << "window: " << window << std::endl;
}

void Input::mouse_callback(GLFWwindow* window, double xpos, double ypos){
    if(!instance_ptr){
        return;
    }
    instance_ptr -> mouse_pos = glm::highp_vec2(xpos, ypos);
}

void Input::poll(){
    if(!instance_ptr){
        return;
    }
    instance_ptr -> last_mouse_pos = instance_ptr -> mouse_pos;
    glfwPollEvents();

}

glm::highp_vec2 Input::get_delta_mouse(){
    if(!instance_ptr){
        return glm::highp_vec2(0);
    }
    return instance_ptr -> mouse_pos - instance_ptr -> last_mouse_pos;
}