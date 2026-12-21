// Ad Maiorem Dei Gloriam!
#include "graphics/camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

glm::vec3 PerspectiveCamera::getOrientation() const
{
    float yawRad = glm::radians(yaw);
    float pitchRad = glm::radians(pitch);
    return glm::vec3{std::cos(yawRad) * std::cos(pitchRad), std::sin(pitchRad), std::sin(yawRad) * std::cos(pitchRad)};
}

glm::vec3 PerspectiveCamera::getRight() const
{
    return glm::normalize(glm::cross(getOrientation(), up));
}

glm::mat4 PerspectiveCamera::getMatrix() const
{
    return getPerspective() * getView();
}

glm::mat4 PerspectiveCamera::getView() const
{
    return glm::lookAt(position, position + getOrientation(), up);
}

glm::mat4 PerspectiveCamera::getPerspective() const
{
    glm::mat4 perspective;
    perspective = glm::perspective(glm::radians(fov), viewAspect, near, far);
    return perspective;
}
