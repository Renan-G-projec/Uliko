// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include "camera.hpp"
#include "fbo.hpp"
#include "game_object.hpp"
#include "mesh.hpp"
#include "scene.hpp"

class BlurDrawer
{
public:
    BlurDrawer(glm::ivec2 screensize, Mesh& screenRec, Shader* maskShader, Shader* blurShader, Shader* screenShader)
        :   mScreenRec{screenRec},
            mBlurFbo{screensize.x, screensize.y, false}, 
            mMaskFbo{screensize.x, screensize.y, false}, 
            pMaskShader{maskShader}, 
            pBlurShader{blurShader},
            pScreenShader{screenShader}
    {};
    BlurDrawer(const BlurDrawer& other) = delete;
    ~BlurDrawer() = default;

    void drawObjectAndBlur(const Scene& scene, const PerspectiveCamera& camera, GameObject& object, const glm::vec3& color = {1.0f, 1.0f, 1.0f});

private:
    Mesh& mScreenRec;
    FBO mBlurFbo;
    FBO mMaskFbo;
    Shader* pMaskShader;
    Shader* pBlurShader;
    Shader* pScreenShader;
};
