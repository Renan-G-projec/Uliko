// Ad Maiorem Dei Gloriam!
#pragma once

#include <cstdint>
#include <string>
#include <assimp/texture.h>
#include "texture.hpp"
#include "mesh.hpp"

struct ModelPart
{
    int16_t meshIndex = -1;
    int16_t textureIndex = -1;
};

struct Model
{
    std::vector<ModelPart> parts;
    std::vector<Mesh> meshes;
    std::vector<Texture> textures;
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
};
