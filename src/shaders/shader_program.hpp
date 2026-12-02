#include <optional>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
struct ShaderProgram final{
private:
    GLuint handle;

private:
    inline ShaderProgram(GLuint handle): handle(handle){};

public:
    static std::optional<ShaderProgram> create_from_source(const char *vertex, const char *fragment);

    // don't know how to approach this, should I forbid copy or should I just do something
    // else? ughh.. I wish I could just use move semantics to avoid these weird and strange
    // errors.
    //void glFree();
    void glUse();
    GLint getUniformLocation(char const *const name);
};