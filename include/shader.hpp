// Ad Maiorem Dei Gloriam!
#pragma ONCE

#include <glad/gl.h>

class Shader
{
public:
    Shader();
    Shader(const char *versrc, const char *fragsrc);
    Shader(const Shader& other) = delete;
    ~Shader();

    void use();

    void attach(const char* filename, GLenum shaderType);
    void link();

private:
    GLuint mId;
};
