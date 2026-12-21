// Ad Maiorem Dei Gloriam!
#include "model_loader.hpp"

#include <algorithm>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <assimp/types.h>
#include <iostream>

Model ModelLoader::loadModel(const std::string &path)
{
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate);

    if (!scene->HasMeshes())
        return Model{};

    Model model;
    model.parts.reserve(scene->mNumMeshes);
    model.meshes.reserve(scene->mNumMeshes);

    for (int meshIndex = 0; meshIndex < scene->mNumMeshes; ++meshIndex)
    {
        const aiMesh *mesh = scene->mMeshes[meshIndex];
        if (!mesh->HasNormals())
        {
            std::cout << "Warning: While loading model " << path
                      << ": Normals not found int mesh " << meshIndex
                      << ". Ignoring mesh...\n";
            continue;
        }
        if (!mesh->HasTextureCoords(0))
        {
            std::cout << "Warning: While loading model " << path
                      << ": UVW mapping not found int mesh " << meshIndex
                      << ". Ignoring mesh...\n";
            continue;
        }

        std::vector<Vertex> meshVertices;
        std::vector<GLuint> meshIndices;

        meshVertices.reserve(mesh->mNumVertices);
        meshIndices.reserve(mesh->mNumFaces *
                            3); // Some primitives can have less indices, but 3
                                // is a good amount to reserve i think ... ?

        for (int vertexIndex = 0;
             vertexIndex < scene->mMeshes[meshIndex]->mNumVertices;
             ++vertexIndex)
        {
            aiVector3D aiVertex = mesh->mVertices[vertexIndex];
            aiVector3D aiNormal = mesh->mNormals[vertexIndex];
            aiVector3D aiUVW = mesh->mTextureCoords[0][vertexIndex];

            meshVertices.emplace_back(aiVertex.x, aiVertex.y, aiVertex.z,
                                      aiNormal.x, aiNormal.y, aiNormal.z,
                                      aiUVW.x, aiUVW.y);

            model.minBoundaries.x = std::min(model.minBoundaries.x, aiVertex.x);
            model.minBoundaries.y = std::min(model.minBoundaries.y, aiVertex.y);
            model.minBoundaries.z = std::min(model.minBoundaries.z, aiVertex.z);

            model.maxBoundaries.x = std::max(model.minBoundaries.x, aiVertex.x);
            model.maxBoundaries.y = std::max(model.minBoundaries.y, aiVertex.y);
            model.maxBoundaries.z = std::max(model.minBoundaries.z, aiVertex.z);
        }

        for (int faceIndex = 0; faceIndex < mesh->mNumFaces; ++faceIndex)
        {
            for (int index = 0; index < mesh->mFaces[faceIndex].mNumIndices;
                 ++index)
            {
                meshIndices.emplace_back(
                    mesh->mFaces[faceIndex].mIndices[index]);
            }
        }

        model.meshes.emplace_back(meshVertices, meshIndices);

        model.parts.emplace_back(meshIndex);
    }

    return model;
}
