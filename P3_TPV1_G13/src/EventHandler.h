#pragma once
#include <SDL3/SDL.h>
class EventHandler
{
public:
	virtual void HandleEvent(const SDL_Event& event) = 0;
};

