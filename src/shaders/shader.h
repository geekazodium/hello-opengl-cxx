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
        static std::optional<ShaderProgram> createFromSource(const char *vertex, const char *fragment);

        void glUse();
        GLuint getUniformLocation(char const *const name);
};