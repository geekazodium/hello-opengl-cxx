#include "shader_list.hpp"
#include <cstdlib>
#include <optional>
#include <vector>

ShaderList* ShaderList::get_instance(){

    static std::optional<ShaderList> instance;

    if(!instance){
        std::optional<ShaderProgram> error_program;
        std::vector<ShaderProgram> programs;
        {
            #include "error_frag.gen.hpp"
            #include "error_vert.gen.hpp"
            error_program = ShaderProgram::create_from_source(
                error_vert, 
                error_frag
            );
        }
        {
            #include "orange_tri_frag.gen.hpp"
            #include "orange_tri_vert.gen.hpp"
            std::optional<ShaderProgram> program = ShaderProgram::create_from_source(
                orange_tri_vert,
                orange_tri_frag
            );
            if(program){
                programs.push_back(program.value());
            }
        }
        if(error_program){
            instance = ShaderList(error_program.value(), programs);
        }
    }
    if(instance){
        return &*instance;
    }
    exit(1);
    return nullptr;
};


ShaderProgram* ShaderList::get_program(size_t index){
    if(index < 0){
        return &error_program;
    }
    if(index >= shader_programs.size()){
        return &error_program;
    }
    return &shader_programs.at(index);
}

ShaderList::ShaderList(ShaderProgram error_program, std::vector<ShaderProgram> shaders):
    shader_programs(shaders),
    error_program(error_program) 
    {};