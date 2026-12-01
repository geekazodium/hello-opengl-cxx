#include "shader_program.hpp"
#include <GL/gl.h>
#include <GL/glext.h>
#include <cstddef>
#include <iostream>
#include <optional>

void printCompileInfoLog(GLuint shader, GLenum shadertype){
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, NULL, infoLog);
    std::cout << "ERROR::SHADER::";
    if(shadertype == GL_FRAGMENT_SHADER){
        std::cout << "FRAGMENT";
    }
    if(shadertype == GL_VERTEX_SHADER){
        std::cout << "VERTEX";
    }
    std::cout << "::COMPILATION_FAILED\n"
            << infoLog << std::endl;
}

void printLinkInfoLog(GLuint program){
    char infoLog[512];
    glGetProgramInfoLog(program, 512, NULL, infoLog);
    std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" 
        << infoLog << std::endl;
}

std::optional<GLuint> compileShader(GLenum type, char const *const src){
    GLuint shader;
    shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        printCompileInfoLog(shader, type);
        glDeleteShader(shader);
        return std::nullopt;
    }
    return shader;
}

std::optional<GLuint> linkShader(GLuint vertex, GLuint fragment){
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    // check for linking errors
    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        printLinkInfoLog(program);
        glDeleteProgram(program);
        return std::nullopt;
    }
    return program;
}

std::optional<ShaderProgram> ShaderProgram::create_from_source(char const * vertex,
                                              char const * fragment) {
    std::optional<GLuint> vertexShader = compileShader(GL_VERTEX_SHADER,vertex);

    std::optional<GLuint> fragmentShader = compileShader(GL_FRAGMENT_SHADER,fragment);
    
    std::optional<GLuint> program = std::nullopt;
    if(vertexShader && fragmentShader){
       program = linkShader(*vertexShader, *fragmentShader);
    }

    if(vertexShader){
        glDeleteShader(*vertexShader);
    }
    if(fragmentShader){
        glDeleteShader(*fragmentShader);
    }
    if(program){
        return ShaderProgram(*program);
    }
    return std::nullopt;
}

void ShaderProgram::glUse(){
    glUseProgram(this->handle);
}

GLint ShaderProgram::getUniformLocation(char const *const name){
    return glGetUniformLocation(this->handle, name);
}