#include <vector>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>
#include "vertex_data.hpp"


VertexData* VertexData::create_from_vtx_uv_norm(std::vector<float> vertexData){
    constexpr int vertexSize = 8;

    if(vertexData.size() % vertexSize != 0){
        return nullptr;
    }
    
    GLuint attrib;
    glGenVertexArrays(1, &attrib);

    GLuint vertexbuffer;
    glGenBuffers(1, &vertexbuffer);
    
    glBindVertexArray(attrib);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);
    return new VertexData(attrib, vertexbuffer, 1, vertexData.size() / vertexSize);

}

VertexData* VertexData::create_from_vtx_uv(std::vector<float> vertexData){
    constexpr int vertexSize = 5;
    if(vertexData.size() % vertexSize != 0){
        return nullptr;
    }
    
    GLuint attrib;
    glGenVertexArrays(1, &attrib);

    GLuint vertexbuffer;
    glGenBuffers(1, &vertexbuffer);
    
    glBindVertexArray(attrib);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    return new VertexData(attrib, vertexbuffer, 1, vertexData.size() / vertexSize);
}

void VertexData::glDraw(){
    glBindVertexArray(vertexAttr);

    glDrawArrays(GL_TRIANGLES, 0, count);
}

VertexData::~VertexData(){
    glDeleteVertexArrays(1, &vertexAttr);
    glDeleteBuffers(1, &vertexBuf);
}