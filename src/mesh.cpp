// Ad Maiorem Dei Gloriam!
#include "mesh.hpp"

Mesh::Mesh(std::vector<Vertex>&& vertices, std::vector<GLuint>&& indices)
    :   mVertices{std::move(vertices)}, 
        mIndices{std::move(indices)},
        mVao{},
        mVbo{mVertices},
        mEbo{mIndices} 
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

void Mesh::draw()
{
    mVao.bind();
    glDrawElements(GL_TRIANGLES, mIndices.size(), GL_UNSIGNED_INT, static_cast<void*>(0));
}
