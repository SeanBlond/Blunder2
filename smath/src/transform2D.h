#ifndef TRASNFORM_2D
#pragma once

#include <vector>
#include "trig.h"
#include "vectors.h"
#include "mat4.h"

namespace smath
{
	class transform2D
	{
	public:
		// Constructors
		transform2D(smath::vec2 position = smath::vec2(0), uint8_t layer = 0, float rotation = float(0), smath::vec2 scale = smath::vec2(1))
			: mPosition(position), mRotation(rotation), mScale(scale), mLayer(layer) {}

		// Modifiers
		// Position
		void addPosition(smath::vec2 position) { this->mPosition += position; }
		void addPosition(float x, float y) { this->mPosition += smath::vec2(x, y); }
		void addPosition(float position) { this->mPosition += smath::vec2(position); }
		void addPositionX(float position) { this->mPosition.x += position; }
		void addPositionY(float position) { this->mPosition.y += position; }

		// Rotation
		void addRotation(float rotation) { this->mRotation += rotation; }

		// Scale
		void addScale(smath::vec2 scale) { this->mScale += scale; }
		void addScale(float x, float y) { this->mScale += smath::vec2(x, y); }
		void addScale(float scale) { this->mScale += smath::vec2(scale); }
		void addScaleX(float scale) { this->mScale.x += scale; }
		void addScaleY(float scale) { this->mScale.y += scale; }

		// Getters
		smath::vec2 getWorldPosition() const
		{
			smath::vec4 posVector = smath::vec4(mPosition, 0.0f, 1.0f);
			if (mpParent) { posVector = mpParent->getParentTransformMatrix() * posVector; }
			return smath::vec2(posVector.x, posVector.y);
		}

		// Functions
		transform2D& operator=(const transform2D& transform);
		smath::mat4 getTransformMatrix();
		smath::mat4 getParentTransformMatrix();

		smath::vec2 mPosition;
		int mLayer;
		smath::vec2 mScale;
		float mRotation;
		transform2D* mpParent = nullptr;


		// Function for checking the collisions of two transforms
		std::vector<vec2> generateCorners() const;
		// Projects all 4 corners onto an axis and returns the min and max scalar values
		static void projectOntoAxis(const std::vector<vec2>& corners, const vec2& axis, float& minProj, float& maxProj);
		static bool checkForTransform2DCollision(const transform2D& transformA, const transform2D& transformB);
	};
}

#endif // !TRASNFORM_2D