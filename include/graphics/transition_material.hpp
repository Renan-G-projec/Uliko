// Ad Maiorem Dei Gloriam!
#pragma once

#include "graphics/material.hpp"
#include "graphics/scene.hpp"

class TransitionRenderMaterial : public RenderMaterial
{
public:
    TransitionRenderMaterial(const RenderMaterial& initialMaterial, Shader* transitionShader, const glm::vec3& direction)
        : RenderMaterial(initialMaterial), mDirection{direction}, pNewMaterial{nullptr}, pTransitionShader{transitionShader}
    {};

    virtual void use(const Scene& scene) override;
    void update(const float dt);

    // Returns if it successifully started a transition.. Should fail if it is alreary transitioning;
    bool transitionTo(RenderMaterial* material, float timeToTransition);

    bool isTransitioning() const { return mTransitioning; }

    virtual Shader* getShader() const override { return mTransitioning ? pTransitionShader : pShader; }

protected:
    float mProgramTime{0.0f};
    float mProgress{0.0f};
    float mTimeToTransition;
    float mTimerToTransition;
    bool mTransitioning{false};

    GLfloat mBorderSize = 0.02f;
    glm::vec3 mBorderColor = { 1.0f, 1.0f, 1.0f };

    GLfloat mTransitionOverlayIntensity = 0.1f;
    glm::vec3 mTransitionOverlayColor = {1.0f, 0.2f, 1.0f};

    glm::vec3 mDirection {0.0f, 1.0f, 0.0f};
    Shader* pTransitionShader;
    RenderMaterial* pNewMaterial;
};

