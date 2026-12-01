// Ad Maiorem Dei Gloriam!
#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

struct PerspectiveCamera
{
    glm::vec3 position = {0.0f, 0.0f, 0.0f};
    float yaw = -90.0f, pitch = 0.0f;
    float viewAspect = 16.0f / 9.0f;
    float fov = 60.0f;
    float near = 0.1f;
    float far = 100.0f;
    
    glm::vec3 up = {0.0f, 1.0f, 0.0f};

    glm::vec3 getOrientation() const;
    glm::vec3 getRight() const;
    glm::mat4 getMatrix() const;

    glm::mat4 getView() const;
    glm::mat4 getPerspective() const;
};

struct OrthographicCamera
{
    glm::vec2 position = {0.0f, 0.0f};
    float zoom = 1.0f;
    float viewAspect = 16.0f / 9.0f;

    glm::mat4 getMatrix() const;
    glm::mat4 getOrthogonal() const;
    glm::mat4 getView() const;
};

