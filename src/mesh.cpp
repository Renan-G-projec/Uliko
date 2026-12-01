// Ad Maiorem Dei Gloriam!
#include "mesh.hpp"

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices)
    :   mNumIndices{indices.size()},
        mVao{},
        mVbo{vertices},
        mEbo{indices}
{
    mVao.bind();
    mVbo.bind();
    mEbo.bind();
    mVao.defineAttribute(0, 3, GL_FLOAT, sizeof(GLfloat) * 8, reinterpret_cast<void *>(0));
    mVao.defineAttribute(1, 3, GL_FLOAT, sizeof(GLfloat) * 8, reinterpret_cast<void *>(3 * sizeof(GLfloat)));
    mVao.defineAttribute(2, 2, GL_FLOAT, sizeof(GLfloat) * 8, reinterpret_cast<void *>(6 * sizeof(GLfloat)));
    mVao.unbind();
    mVbo.unbind();
    mEbo.unbind();
};

Mesh::Mesh(VAO&& vao, const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices)
    :   mNumIndices{indices.size()},
        mVao{std::move(vao)},
        mVbo{vertices},
        mEbo{indices}
{
    
}

void Mesh::bind()
{
    mVao.bind();
}

void Mesh::draw()
{
    mVao.bind();
    glDrawElements(GL_TRIANGLES, mNumIndices, GL_UNSIGNED_INT, static_cast<void*>(0));
}

void Mesh::unbind()
{
    mVao.unbind();
}
