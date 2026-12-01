#include <optional>
#include <vector>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
#include <GLFW/glfw3.h>
#include "vertex_data.hpp"

// std::optional<VertexData> VertexData::create_from_vtx_elem(std::vector<float> vertexData, int vertexSize, std::vector<int> indicies){
//     if(vertexData.size() % vertexSize != 0){
//         return std::nullopt;
//     }
    
//     GLuint attrib;
//     glGenVertexArrays(1, &attrib);

//     GLuint vertexbuffer;
//     glGenBuffers(1, &vertexbuffer);

//     GLuint elementbuffer;
//     glGenBuffers(1, &elementbuffer);

//     glBindVertexArray(attrib);
//     glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
//     glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);

//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementbuffer);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicies.size() * sizeof(int), indicies.data(), GL_STATIC_DRAW);

//     glVertexAttribPointer(0, vertexSize, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)0);
//     glEnableVertexAttribArray(0);
//     return VertexData(attrib, vertexbuffer, elementbuffer, indicies.size());
// }

std::optional<VertexData> VertexData::create_from_vtx_uv(std::vector<float> vertexData){
    int vertexSize = 5;
    if(vertexData.size() % vertexSize != 0){
        return std::nullopt;
    }
    
    GLuint attrib;
    glGenVertexArrays(1, &attrib);

    GLuint vertexbuffer;
    glGenBuffers(1, &vertexbuffer);

    // GLuint elementbuffer;
    // glGenBuffers(1, &elementbuffer);

    glBindVertexArray(attrib);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, vertexSize * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    return VertexData(attrib, vertexbuffer, 1, vertexData.size() / vertexSize);
}

void VertexData::glDraw(){
    glBindVertexArray(vertexAttr);

    glDrawArrays(GL_TRIANGLES, 0, count);
}
