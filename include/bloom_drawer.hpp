// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include "camera.hpp"
#include "fbo.hpp"
#include "game_object.hpp"
#include "mesh.hpp"
#include "scene.hpp"

class BloomDrawer
{
public:
    BloomDrawer(glm::ivec2 screensize, Mesh& screenRec, Shader* maskShader, Shader* blurShader, Shader* screenShader)
        :   mScreenRec{screenRec},
            mBlurFboA{screensize.x, screensize.y, false}, 
            mBlurFboB{screensize.x, screensize.y, false},
            mMaskFbo{screensize.x, screensize.y, false}, 
            pMaskShader{maskShader}, 
            pBlurShader{blurShader},
            pScreenShader{screenShader}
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
    Shader* pMaskShader;
    Shader* pBlurShader;
    Shader* pScreenShader;
};
