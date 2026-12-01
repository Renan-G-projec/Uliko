// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>
#include <glad/gl.h>

#include "vertex.hpp"
#include "vbo.hpp"
#include "ebo.hpp"
#include "vao.hpp"

class Mesh
{
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices);
    Mesh(VAO&& vao, const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices); // This is a lower level constructor, the vao should be configured before
    Mesh(Mesh&& other) = default;
    Mesh(const Mesh& other) = delete;
    ~Mesh() = default;

    void bind();
    void draw();
    void unbind();

private:
    size_t mNumIndices;

    VAO mVao;
    VBO mVbo;
    EBO mEbo; 
};
