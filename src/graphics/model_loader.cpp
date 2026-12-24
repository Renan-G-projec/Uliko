// Ad Maiorem Dei Gloriam!
#include "graphics/model_loader.hpp"
#include "graphics/model_manager.hpp"
#include "graphics/render_material.hpp"
#include "graphics/shader.hpp"
#include "graphics/shader_manager.hpp"
#include "graphics/texture_manager.hpp"
#include "graphics/vao.hpp"

#include <assimp/material.h>
#include <assimp/texture.h>
#include <assimp/vector3.h>
#include <sstream>
#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <assimp/types.h>

std::optional<Model> ModelLoader::loadModel(const std::string& path, TextureManager& textureManager, ShaderManager& shaderManager, bool isLit)
{
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(path, aiProcess_Triangulate);

    if (!scene || !scene->HasMeshes())
    {
        std::cerr << "Error: Could not load model at path " << path << ".\n";
        return std::nullopt;
    }

    Model model;

    model.parts.reserve(scene->mNumMeshes);
    model.meshes.reserve(scene->mNumMeshes);

    processModelMaterials(scene, "assets/models/", model, textureManager, shaderManager, isLit);

    for (int meshIndex = 0; meshIndex < scene->mNumMeshes; ++meshIndex)
    {
        aiMesh *mesh = scene->mMeshes[meshIndex];
        bool hasUv = mesh->HasTextureCoords(0);
        bool hasNormals = mesh->HasNormals();
        int materialIndex = mesh->mMaterialIndex;

        glm::vec3 minBounds {0.0f};
        glm::vec3 maxBounds{0.0f};

        for (int i = 0; i < mesh->mNumVertices; ++i) 
        {
            aiVector3D vertice = mesh->mVertices[i];
            
            model.minBoundaries.x = std::min(vertice.x, model.minBoundaries.x);
            model.minBoundaries.y = std::min(vertice.y, model.minBoundaries.y);
            model.minBoundaries.z = std::min(vertice.z, model.minBoundaries.z);

            model.maxBoundaries.x = std::max(vertice.x, model.maxBoundaries.x);
            model.maxBoundaries.y = std::max(vertice.y, model.maxBoundaries.y);
            model.maxBoundaries.z = std::max(vertice.z, model.maxBoundaries.z);
        }
        model.meshes.emplace_back(processMesh(mesh));

        model.parts.emplace_back(meshIndex, materialIndex, hasNormals, hasUv);
    }

    return model;
}

Mesh ModelLoader::processMesh(aiMesh *mesh) {
    std::vector<GLuint> meshIndices;
    meshIndices.reserve(mesh->mNumFaces *3); // Some primitives can have less indices, but 3
                                                // is a good amount to reserve i think ... ?

    for (int faceIndex = 0; faceIndex < mesh->mNumFaces; ++faceIndex)
    {
        for (int index = 0; index < mesh->mFaces[faceIndex].mNumIndices; ++index)
        {
            meshIndices.emplace_back(mesh->mFaces[faceIndex].mIndices[index]);
        }
    }

    if (mesh->HasNormals() && mesh->HasTextureCoords(0))
    {
        std::vector<Vertex> meshVertices;

        meshVertices.reserve(mesh->mNumVertices);

        for (int vertexIndex = 0; vertexIndex < mesh->mNumVertices; ++vertexIndex)
        {
            aiVector3D aiVertex = mesh->mVertices[vertexIndex];
            aiVector3D aiNormal = mesh->mNormals[vertexIndex];
            aiVector3D aiUVW = mesh->mTextureCoords[0][vertexIndex];

            meshVertices.emplace_back(aiVertex.x, aiVertex.y, aiVertex.z, aiNormal.x, aiNormal.y, aiNormal.z, aiUVW.x, aiUVW.y);
        }

        
        return Mesh{meshVertices, meshIndices};
    }

    if (mesh->HasNormals() && !mesh->HasTextureCoords(0))
    {
        std::vector<GLfloat> meshVertices;
        for (int vertexIndex = 0; vertexIndex < mesh->mNumVertices; ++vertexIndex)
        {
            aiVector3D aiVertex = mesh->mVertices[vertexIndex];
            aiVector3D aiNormal = mesh->mNormals[vertexIndex];

            meshVertices.push_back(aiVertex.x);
            meshVertices.push_back(aiVertex.y);
            meshVertices.push_back(aiVertex.z);
            meshVertices.push_back(aiNormal.x);
            meshVertices.push_back(aiNormal.y);
            meshVertices.push_back(aiNormal.z);
        }

        VAO vao;
        vao.bind();

        VBO vbo{meshVertices};
        vbo.bind();

        EBO ebo{meshIndices};
        ebo.bind();

        vao.defineAttribute(0, 3, GL_FLOAT, 6 * sizeof(GLfloat), reinterpret_cast<void*>(0));
        vao.defineAttribute(1, 3, GL_FLOAT, 6 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));

        return Mesh{std::move(vao), std::move(vbo), std::move(ebo), meshIndices.size()};
    }


    if (!mesh->HasNormals() && mesh->HasTextureCoords(0))
    {
        std::vector<GLfloat> meshVertices;
        for (int vertexIndex = 0; vertexIndex < mesh->mNumVertices; ++vertexIndex)
        {
            aiVector3D aiVertex = mesh->mVertices[vertexIndex];
            aiVector3D aiUVW = mesh->mTextureCoords[0][vertexIndex];

            meshVertices.push_back(aiVertex.x);
            meshVertices.push_back(aiVertex.y);
            meshVertices.push_back(aiVertex.z);
            meshVertices.push_back(aiUVW.x);
            meshVertices.push_back(aiUVW.y);
        }

        VAO vao;
        vao.bind();

        VBO vbo{meshVertices};
        vbo.bind();

        EBO ebo{meshIndices};
        ebo.bind();

        vao.defineAttribute(0, 3, GL_FLOAT, 5 * sizeof(GLfloat), reinterpret_cast<void*>(0));
        vao.defineAttribute(1, 2, GL_FLOAT, 5 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));

        return Mesh{std::move(vao), std::move(vbo), std::move(ebo), meshIndices.size()};
    }

    return Mesh{{}, {}};
}

void ModelLoader::processModelMaterials(const aiScene* scene, const std::string& modelPath, Model& model, TextureManager& textureManager, ShaderManager& shaderManager, bool isLit)
{
    if (!scene->HasMaterials()) return;
    
    for (int materialIndex = 0; materialIndex < scene->mNumMaterials; ++materialIndex)
    {
        RenderMaterial renderMaterial{};
        renderMaterial.setIsLit(isLit);

        aiMaterial* material = scene->mMaterials[materialIndex];

        aiString albedoPath;
        aiReturn albedoSuccess = material->GetTexture(aiTextureType_DIFFUSE, 0, &albedoPath);

        aiString specularPath;
        aiReturn specularSuccess = material->GetTexture(aiTextureType_SPECULAR, 0, &specularPath);

        if (albedoSuccess == aiReturn_SUCCESS)
        {
            Texture* albedoTexture = textureManager.getTexture(modelPath + std::string(albedoPath.C_Str()));
            renderMaterial.setIsSolidColor(false);
            renderMaterial.setAlbedo(albedoTexture);

            renderMaterial.setShader(shaderManager.getShader("default"));
        }
        else
        {
            aiColor3D solidColor{0.0f};
            material->Get(AI_MATKEY_COLOR_DIFFUSE, solidColor);
            renderMaterial.setIsSolidColor(true);
            renderMaterial.setSolidColor({solidColor.r, solidColor.g, solidColor.b});

            renderMaterial.setShader(shaderManager.getShader("solid_color"));
        }

        if (specularSuccess == aiReturn_SUCCESS)
        {
            Texture* specularTexture = textureManager.getTexture(modelPath + std::string(specularPath.C_Str()));
            renderMaterial.setSpecular(specularTexture);
        } 

        if (isLit)
        {
            ai_real shininess = 8.0f;
            material->Get(AI_MATKEY_SHININESS, shininess);
            
            ai_real specularIntensity = 8.0f;
            material->Get(AI_MATKEY_SPECULAR_FACTOR, specularIntensity);
            
            renderMaterial.setShininess(shininess);
            renderMaterial.setSpecularIntensity(specularIntensity);
        }

        model.materials.push_back(renderMaterial);
    }
}
