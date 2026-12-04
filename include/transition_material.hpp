// Ad Maiorem Dei Gloriam!
#pragma once

#include "material.hpp"
#include "scene.hpp"

class TransitionRenderMaterial : public RenderMaterial
{
public:
    TransitionRenderMaterial(const RenderMaterial& materialToChange, RenderMaterial* newMaterial, Shader* transitionShader, const glm::vec3& direction)
        : RenderMaterial(materialToChange), mDirection{direction}, pNewMaterial{newMaterial}
    {
        pShader = transitionShader;
    };

    virtual void use(const Scene& scene) override;
    void update(const float time);

    bool isFinished() const { return mIsFinished; }

protected:
    float mTime{0.0f};
    float mProgress{0.0f};
    bool mIsFinished{false};
    glm::vec3 mDirection;

    RenderMaterial* pNewMaterial;
};

