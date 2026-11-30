// Ad Maiorem Dei Gloriam!
#include "model_loader.hpp"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

Model ModelLoader::loadModel(const std::string& path)
{
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate);

    if (!scene->HasMeshes()) return Model{};

    Model model;
    model.parts.reserve(scene->mNumMeshes);
    model.meshes.reserve(scene->mNumMeshes);
    model.textures.reserve(scene->mNumTextures);

    for (int meshIndex = 0; meshIndex < scene->mNumMeshes; ++meshIndex)
    {
        const aiMesh* mesh = scene->mMeshes[meshIndex];

        std::vector<Vertex> meshVertices;
        std::vector<GLuint> meshIndices;

        meshVertices.reserve(mesh->mNumVertices);
        meshIndices.reserve(mesh->mNumFaces * 3); // Some primitives can have less indices, but 3 is a good amount to reserve i think ... ?

        for (int vertexIndex = 0; vertexIndex < scene->mMeshes[meshIndex]->mNumVertices; ++vertexIndex)
        {
            aiVector3D aiVertex = mesh->mVertices[vertexIndex];
            aiVector3D aiNormal = mesh->mNormals[vertexIndex];
            aiVector3D aiUVW = mesh->mTextureCoords[0][vertexIndex];

            meshVertices.emplace_back(aiVertex.x, aiVertex.y, aiVertex.z, aiNormal.x, aiNormal.y, aiNormal.z, aiUVW.x, aiUVW.y);
        }

        for (int faceIndex = 0; faceIndex < mesh->mNumFaces; ++faceIndex)
        {
            for (int index = 0; index < mesh->mFaces[faceIndex].mNumIndices; ++index) 
            {
                meshIndices.emplace_back(mesh->mFaces[faceIndex].mIndices[index]);
            }
        }

        model.meshes.emplace_back(std::move(meshVertices), std::move(meshIndices));
        
        int16_t textureIndex = -1;
        /* 
         * TODO: Add a way to check for the albedo textures and if
         * found push to the model.parts vector. 
        */
    }

    return model;
}
