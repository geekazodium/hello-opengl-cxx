#include <optional>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glext.h>
struct ShaderProgram final{
    private:
    GLuint handle;

    private:
    inline ShaderProgram(GLuint handle){
        this->handle = handle;
    };
    public:
        static std::optional<ShaderProgram> create_from_source(const char *vertex, const char *fragment);

        void glUse();
        GLint getUniformLocation(char const *const name);
};