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
    static std::optional<VertexData> createFromSource(std::vector<float> vertexData, int vertexSize, std::vector<int> indicies);

    void glDraw();
};