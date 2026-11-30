#include <optional>
#include <vector>
#include "shader_program.h"

class ShaderList{
private:
    ShaderList(ShaderProgram error_program, std::vector<ShaderProgram> shader_programs);
    // ~ShaderList();

    std::vector<ShaderProgram> shader_programs;
    ShaderProgram error_program;

public:
    static ShaderList* get_instance();
    ShaderProgram* get_program(size_t index);
};