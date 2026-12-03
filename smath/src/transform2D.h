#ifndef TRASNFORM_2D
#pragma once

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
		smath::vec2 getWorldPosition()
		{
			smath::vec4 posVector = smath::vec4(mPosition, 0.0f, 1.0f);
			if (mpParent) { posVector = mpParent->getParentTransformMatrix() * posVector; }
			return smath::vec2(posVector.x, posVector.y);
		}

		// Functions
		transform2D& operator=(const transform2D& transform)
		{
			this->mPosition = transform.mPosition;
			this->mLayer = transform.mLayer;
			this->mRotation = transform.mRotation;
			this->mScale = transform.mScale;
			this->mpParent = transform.mpParent;

			return *this;
		}
		smath::mat4 getTransformMatrix()
		{
			// Applying transformations
			smath::mat4 transformMatrix = smath::mat4();
			if (mpParent) { transformMatrix *= mpParent->getParentTransformMatrix(); }
			transformMatrix *= smath::translate(smath::vec3(mPosition, (float)mLayer / 255.0f));
			transformMatrix *= smath::rotateZ(smath::DEG2RAD * mRotation);
			transformMatrix *= smath::scale(smath::vec3(mScale, 1.0f));

			return transformMatrix;
		}
		smath::mat4 getParentTransformMatrix()
		{
			// Applying transformations
			smath::mat4 transformMatrix = smath::mat4();
			if (mpParent) { transformMatrix *= mpParent->getParentTransformMatrix(); }
			transformMatrix *= smath::translate(smath::vec3(mPosition, 0.0f));
			transformMatrix *= smath::rotateZ(smath::DEG2RAD * mRotation);

			return transformMatrix;
		}

		smath::vec2 mPosition;
		int mLayer;
		smath::vec2 mScale;
		float mRotation;
		transform2D* mpParent = nullptr;
	};
}

#endif // !TRASNFORM_2D