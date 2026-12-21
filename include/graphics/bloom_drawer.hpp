// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include "graphics/camera.hpp"
#include "graphics/fbo.hpp"
#include "graphics/mesh.hpp"
#include "graphics/scene.hpp"
#include "game_object.hpp"

class BloomDrawer
{
public:
    BloomDrawer(glm::ivec2 screensize, Mesh& screenRec, Shader* screenShader, const char *maskShaderVertexSrc, const char *maskShaderFragmentSrc, const char *blurShaderVertexSrc, const char *blurShaderFragmentSrc)
        :   mScreenRec{screenRec},
            mBlurFboA{screensize.x, screensize.y, false}, 
            mBlurFboB{screensize.x, screensize.y, false},
            mMaskFbo{screensize.x, screensize.y, false}, 
            pScreenShader{screenShader},
            mMaskShader{maskShaderVertexSrc, maskShaderFragmentSrc},
            mBlurShader{blurShaderVertexSrc, blurShaderFragmentSrc}
            
    {};
    BloomDrawer(const BloomDrawer& other) = delete;
    ~BloomDrawer() = default;

    void clear();
    void renderObject(const Scene& scene, const PerspectiveCamera& camera, GameObject& object, const glm::vec4& color = {1.0f, 1.0f, 1.0f, 1.0f}, short passes = 2);
    void renderBloom(); // Draws all the bloom effect to the screen respectivelly

private:
    Mesh& mScreenRec;
    FBO mBlurFboA, mBlurFboB;
    FBO mMaskFbo;

    FBO* pLastDrawFBO;
    Shader* pScreenShader;

    Shader mMaskShader;
    Shader mBlurShader;
};
