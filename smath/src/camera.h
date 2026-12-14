#ifndef CAMERA
#pragma once

#include "color.h"
#include "vectors.h"
#include "mat4.h"
#include "trig.h"

namespace smath
{
    struct Camera
    {
        // Constructor
        Camera(smath::vec2 position = smath::vec2(0), float scale = 10.0f, float rotation = 0.0f, float aspectRatio = 1.0f, smath::Color backgroundColor = smath::Color(0))
            : mPosition(position), mAspectRatio(aspectRatio), mScale(scale), mRotation(rotation) {}

        // Setters
        void setAspectRatio(smath::vec2 dimensions);
        void setAspectRatio(float width, float height) { setAspectRatio(smath::vec2(width, height)); }

        // Getters
        smath::mat4 getProjectionMatrix();

        // Corner Position Getters
        smath::vec2 getTopLeft() const;
        smath::vec2 getTopMiddle() const;
        smath::vec2 getTopRight() const;
        smath::vec2 getCenterLeft() const;
        smath::vec2 getCenterMiddle() const;
        smath::vec2 getCenterRight() const;
        smath::vec2 getBottomLeft() const;
        smath::vec2 getBottomMiddle() const;
        smath::vec2 getBottomRight() const;

        // Member variables
        smath::vec3 mBackgroundColor;
        smath::vec2 mPosition;
        float mScale;
        float mRotation;
        float mAspectRatio;
    };
}

#endif // !CAMERA
