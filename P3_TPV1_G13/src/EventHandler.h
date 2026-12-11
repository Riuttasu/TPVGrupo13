#include <SDL3/SDL.h>
#ifndef EVENTHANDLER_H
#define EVENTHANDLER_H
class EventHandler
{
public:
	virtual void handleEvent(const SDL_Event& event) = 0;
};

#endif // !EVENTHANDLER_H
