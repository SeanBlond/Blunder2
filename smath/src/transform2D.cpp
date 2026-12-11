#include "transform2D.h"

using namespace smath;

// Function definitions
transform2D& transform2D::operator=(const transform2D& transform)
{
	this->mPosition = transform.mPosition;
	this->mLayer = transform.mLayer;
	this->mRotation = transform.mRotation;
	this->mScale = transform.mScale;
	this->mpParent = transform.mpParent;

	return *this;
}
smath::mat4 transform2D::getTransformMatrix()
{
	// Applying transformations
	smath::mat4 transformMatrix = smath::mat4();
	if (mpParent) { transformMatrix *= mpParent->getParentTransformMatrix(); }
	transformMatrix *= smath::translate(smath::vec3(mPosition, (float)mLayer / 255.0f));
	transformMatrix *= smath::rotateZ(smath::DEG2RAD * mRotation);
	transformMatrix *= smath::scale(smath::vec3(mScale, 1.0f));

	return transformMatrix;
}
smath::mat4 transform2D::getParentTransformMatrix()
{
	// Applying transformations
	smath::mat4 transformMatrix = smath::mat4();
	if (mpParent) { transformMatrix *= mpParent->getParentTransformMatrix(); }
	transformMatrix *= smath::translate(smath::vec3(mPosition, 0.0f));
	transformMatrix *= smath::rotateZ(smath::DEG2RAD * mRotation);

	return transformMatrix;
}

std::vector<vec2> transform2D::generateCorners() const
{
	smath::vec2 position = getWorldPosition();

	// Generating the paths
	std::vector<vec2> corners =
	{
		{ position + smath::vec2(-1, -1) * 0.5f * mScale },
		{ position + smath::vec2(-1,  1) * 0.5f * mScale },
		{ position + smath::vec2(1,  1) * 0.5f * mScale },
		{ position + smath::vec2( 1, -1) * 0.5f * mScale },
	};

	// Rotating each path
	if (mRotation != 0.0f)
	{
		for (vec2 corner : corners)
		{
			vec2 oldCorner = corner;
			corner = smath::vec2(
					oldCorner.x * cos(mRotation * smath::DEG2RAD) - oldCorner.y * sin(mRotation * smath::DEG2RAD),
					oldCorner.x * sin(mRotation * smath::DEG2RAD) - oldCorner.y * cos(mRotation * smath::DEG2RAD)
				);
		}
	}

	// Returning the paths
	return corners;
}

// Function for checking the collisions of two transforms
void transform2D::projectOntoAxis(const std::vector<vec2>& corners, const vec2& axis, float& minProj, float& maxProj)
{
	minProj = dot(corners[0], axis);
	maxProj = minProj;

	for (int i = 1; i < 4; ++i) {
		float proj = dot(corners[i], axis);
		if (proj < minProj) minProj = proj;
		if (proj > maxProj) maxProj = proj;
	}
}
bool transform2D::checkForTransform2DCollision(const transform2D& transformA, const transform2D& transformB)
{
	auto cornersA = transformA.generateCorners();
	auto cornersB = transformB.generateCorners();

	// Defining the 4 axis to test for projection
	std::vector<vec2> axes = {
		cornersA[1] - cornersA[0], // A's local X axis
		cornersA[3] - cornersA[0], // A's local Y axis
		cornersB[1] - cornersB[0], // B's local X axis
		cornersB[3] - cornersB[0]  // B's local Y axis
	};

	// Looping through each axis and projecting the corners onto them
	for (const auto& axis : axes)
	{
		float minA, maxA, minB, maxB;
		projectOntoAxis(cornersA, axis, minA, maxA);
		projectOntoAxis(cornersB, axis, minB, maxB);

		// Check for a separating gap between the two projections
		if (maxA < minB || maxB < minA)
		{
			// Axis fails to project onto mins & maxes, return false :(
			return false;
		}
	}

	// Overlap on all axis, return true!
	return true;
}