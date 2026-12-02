#ifndef TIME
#pragma once

#include <iostream>
#include <mutex>
#include <SDL3/SDL.h>

class Time
{
private:
	// Member variables
	uint64_t mTime = 0;
	uint64_t mPreviousTime = 0;
	uint64_t mInitialTime = 0;
	uint64_t mPausedTime = 0;
	bool mPaused = false;

public:
	// Constructor
	Time() {}

	// Updating Values
	bool init()
	{
		mInitialTime = mPreviousTime = mTime = SDL_GetTicksNS();
		return true;
	}
	void UpdateTime()
	{
		// If paused, do nothing
		if (mPaused)
			return;

		mPreviousTime = mTime;
		mTime = SDL_GetTicksNS();
	}

	void Pause()
	{
		// If already paused, return out
		if (mPaused)
			return;

		// Setting pause to be true
		mPaused = true;

		// Modifying time values
		mPausedTime = SDL_GetTicksNS();
		mPreviousTime = mTime = 0;
	}
	void Unpause()
	{
		// If already unpaused, return out
		if (!mPaused)
			return;

		// Setting pause to be false
		mPaused = false;

		// Modifying runtime
		mInitialTime += SDL_GetTicksNS() - mPausedTime;

		// Resetting time values
		mPreviousTime = mTime = SDL_GetTicksNS();
	}

	// Getters
	float getTime() { return SDL_GetTicksNS() - mInitialTime; }
	float getTimeInSeconds() { return getTime() / 1000000000.0f; }
	float deltaTime() { return (mTime - mPreviousTime) / 1000000000.0f; }
	int getFPS() { return (int)round(1.0f / deltaTime()); }
	float getHertz() { return (1.0f / deltaTime()); }
};

#endif // !TIME