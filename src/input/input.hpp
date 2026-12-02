#include <GLFW/glfw3.h>
#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float2_precision.hpp>
#include "../class_utils.hpp"

class Input final{
    private:
    static Input* instance_ptr;
    Input(GLFWwindow* window);

    glm::highp_vec2 last_mouse_pos;
    glm::highp_vec2 mouse_pos;
    GLFWwindow* window;

    public:
    // static Input* get_instance();
    static void init_instance(GLFWwindow* window);
    static void uninit_instance();

    static void mouse_callback(GLFWwindow* window, double xpos, double ypos);
    static void poll();
    static glm::highp_vec2 get_delta_mouse();

    FORBID_COPY(Input)
};