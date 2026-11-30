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

public:
	// Constructor
	Time() {}

	// Updating Values
	bool init()
	{
		mTime = SDL_GetTicksNS();
		mPreviousTime = 0;

		return true;
	}
	void UpdateTime()
	{
		mPreviousTime = mTime;
		mTime = SDL_GetTicksNS();
	}

	// Getters
	float getTime() { return SDL_GetTicksNS(); }
	float getTimeInSeconds() { return SDL_GetTicksNS() / 1000000000.0f; }
	float deltaTime() { return (mTime - mPreviousTime) / 1000000000.0f; }
	int getFPS() { return (int)round(1.0f / deltaTime()); }
	float getHertz() { return (1.0f / deltaTime()); }
};

#endif // !TIME