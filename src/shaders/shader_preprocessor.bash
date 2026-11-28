#/bin/bash

## bash script required to preprocess the shaders to hpp to use in project

SHADERS=$(ls | grep -oP '^.*(?=.glsl$)')

for CURRENT_SHADER in $SHADERS
do
    ## echo starting section to declare variable name
    echo 'const char* '${CURRENT_SHADER}' = R""(' > ${CURRENT_SHADER}.gen.hpp
    ## append contents after preprocessing to string literal
    ## copy it to c file ext to ensure compiler understands to preprocess
    cp ${CURRENT_SHADER}.glsl ${CURRENT_SHADER}.c
    ## copy version directive from file.
    cat ${CURRENT_SHADER}.c | grep '#version' >> ${CURRENT_SHADER}.gen.hpp
    sed -i '/#version/d' ${CURRENT_SHADER}.c

    gcc ${CURRENT_SHADER}.c -E -P >> ${CURRENT_SHADER}.gen.hpp
    ## append ending
    echo ')"";' >> ${CURRENT_SHADER}.gen.hpp

    ## cleanup
    rm ${CURRENT_SHADER}.c
done