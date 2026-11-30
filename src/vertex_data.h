#include <GL/gl.h>
#include <GL/glext.h>
#include <optional>
#include <vector>
struct VertexData final{
    private:
    GLuint vertexAttr;
    GLuint vertexBuf;
    GLuint elementBuf;
    unsigned int count;

    private:
    inline VertexData(GLuint attrib, GLuint vertex, GLuint element, unsigned int count){
        vertexAttr = attrib;
        vertexBuf = vertex;
        elementBuf = element;
        this->count = count;
    };

    public:
    // static std::optional<VertexData> create_from_vtx_elem(std::vector<float> vertexData, int vertexSize, std::vector<int> indicies);
    static std::optional<VertexData> create_from_vtx_uv(std::vector<float> vertexData);

    void glDraw();
};