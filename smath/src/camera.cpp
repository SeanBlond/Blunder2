#include "camera.h"
using namespace smath;

// Setter definitions
void Camera::setAspectRatio(smath::vec2 dimensions)
{
    // Calulcating aspect ratio
    float aspectRatio = (dimensions.x = 0.0f ? 0.0f : dimensions.y / dimensions.x); // Checking if dividing by 0

    // Setting aspect ratio
    mAspectRatio = aspectRatio;
}

// Gette definitions
smath::mat4 Camera::getProjectionMatrix()
{
    smath::mat4 projectionMatrix = smath::mat4();
    projectionMatrix *= smath::scale(smath::vec3(1.0f) / smath::vec3(mScale, mScale * mAspectRatio, 1.0f));
    projectionMatrix *= smath::rotateZ(smath::DEG2RAD * mRotation);
    projectionMatrix *= smath::translate(smath::vec3(mPosition, 0.0f));

    return projectionMatrix;
}

// Corner Position Getters
smath::vec2 Camera::getTopLeft() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(-mScale, -mScale * mAspectRatio);
}
smath::vec2 Camera::getTopMiddle() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(-mScale, 0.0f);
}
smath::vec2 Camera::getTopRight() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(-mScale, mScale * mAspectRatio);
}
smath::vec2 Camera::getCenterLeft() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(0.0f, -mScale * mAspectRatio);
}
smath::vec2 Camera::getCenterMiddle() const
{
    return mPosition * smath::vec2(1, -1);
}
smath::vec2 Camera::getCenterRight() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(0.0f, mScale * mAspectRatio);
}
smath::vec2 Camera::getBottomLeft() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(mScale, -mScale * mAspectRatio);
}
smath::vec2 Camera::getBottomMiddle() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(mScale, 0.0f);
}
smath::vec2 Camera::getBottomRight() const
{
    return mPosition * smath::vec2(1, -1) + smath::vec2(mScale, mScale * mAspectRatio);
}