// Ad Maiorem Dei Gloriam!
#pragma once

#include <vector>
#include <glad/gl.h>

#include "graphics/vertex.hpp"
#include "graphics/vbo.hpp"
#include "graphics/ebo.hpp"
#include "graphics/vao.hpp"

class Mesh
{
public:
    Mesh() = default;
    Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices);
    Mesh(VAO&& vao, VBO&& vbo, EBO&& ebo, size_t numIndices); // This is a lower level constructor, the vao should be configured before
    Mesh(Mesh&& other) = default;
    Mesh& operator=(Mesh&& other);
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
