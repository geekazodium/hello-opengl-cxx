cmake_minimum_required(VERSION 3.10)

project(HelloGL)

file(GLOB_RECURSE ALL_SRCS
    "${CMAKE_SOURCE_DIR}/src/*.h"
    "${CMAKE_SOURCE_DIR}/src/*.c"
    "${CMAKE_SOURCE_DIR}/src/*.hpp"
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

include_directories(src)

add_custom_command(
    OUTPUT shaders.gen.hpp
    COMMAND cd ${CMAKE_SOURCE_DIR}/src/shaders && ./shader_preprocessor.bash
    COMMENT "converting shaders to headers"
    VERBATIM
)

add_custom_target(preprocess_shaders DEPENDS shaders.gen.hpp)

add_executable(HelloGL ${ALL_SRCS})
add_dependencies(HelloGL preprocess_shaders)

## compile options
target_compile_options(HelloGL PUBLIC -Wno-unused-parameter -Wall -Werror)
target_link_libraries(HelloGL -lglfw -lGL)