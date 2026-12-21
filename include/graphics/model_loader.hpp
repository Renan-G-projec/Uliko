// Ad Maiorem Dei Gloriam!
#pragma once

#include <cstdint>
#include <string>
#include <assimp/texture.h>
#include <assimp/mesh.h>
#include <glm/vec3.hpp>
#include "graphics/texture.hpp"
#include "graphics/mesh.hpp"

struct ModelPart
{
    int16_t meshIndex = -1;
    bool hasNormals = true;
    bool hasUV = true;
};

struct Model
{
    std::vector<ModelPart> parts;
    std::vector<Mesh> meshes;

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

    Model loadModel(const std::string& path);

private:
    Texture loadTextureFromTexels(const aiTexture& tex);
    Mesh processMesh(aiMesh* mesh);
};
