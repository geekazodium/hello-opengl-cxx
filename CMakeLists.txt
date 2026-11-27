cmake_minimum_required(VERSION 3.10)

project(HelloGL)

file(GLOB_RECURSE ALL_SRCS
    "{PROJECT_SOURCE_DIR}/src/.*h"
    "{PROJECT_SOURCE_DIR}/src/.*c"
    "{PROJECT_SOURCE_DIR}/src/.*hpp"
    "{PROJECT_SOURCE_DIR}/src/.*cpp"
)

include_directories(src)

add_executable(HelloGL ${ALL_SRCS})

target_compile_options(HelloGL PUBLIC -Wno-unused-parameter -Wall -Werror)
