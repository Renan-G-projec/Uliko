// Ad Maiorem Dei Gloriam!
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <assimp/texture.h>
#include <assimp/mesh.h>
#include <assimp/material.h>
#include <assimp/scene.h>
#include <glm/vec3.hpp>
#include "graphics/render_material.hpp"
#include "graphics/mesh.hpp"
#include "graphics/shader_manager.hpp"
#include "graphics/texture_manager.hpp"

struct ModelPart
{
    int16_t meshIndex = -1;
    int16_t materialIndex = -1;

    bool hasNormals = true;
    bool hasUv = true;
};

struct Model
{
    std::vector<ModelPart> parts;
    std::vector<Mesh> meshes;
    std::vector<RenderMaterial> materials;

    glm::vec3 minBoundaries{0.0f};
    glm::vec3 maxBoundaries{0.0f};
};

// This class is a wrapper that translates
// the model loader (assimp) structures to
// the project data structures.

class ModelLoader
{
public:
    ModelLoader() = default;
    ModelLoader(const ModelLoader& other) = delete;

    std::optional<Model> loadModel(const std::string& path, TextureManager& textureManager, ShaderManager& shaderManager, bool isLit = true);

private:

    Mesh processMesh(aiMesh* mesh);

    void processModelMaterials(const aiScene* scene, const std::string& modelPath, Model& model, TextureManager& manager, ShaderManager& shaderManager, bool isLit);
};
