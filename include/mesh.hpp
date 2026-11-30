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
    Mesh(std::vector<Vertex>&& vertices, std::vector<GLuint>&& indices);
    Mesh(Mesh&& other) = default;
    Mesh(const Mesh& other) = delete;
    ~Mesh() = default;

    void draw();

private:
    std::vector<Vertex> mVertices;
    std::vector<GLuint> mIndices;

    VAO mVao;
    VBO mVbo;
    EBO mEbo; 
};
