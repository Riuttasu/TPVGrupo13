#pragma once
// Includes
#include <functional>
#include "Label.h"
#include "EventHandler.h"
// Clase principal
class Button : public Label, public EventHandler
{
private:
	Callback func;
public:
	// Construccion y destruccion
	Button(Point2D<float> pos, Callback func);
	~Button();
};
// Alias
using Callback = std::function<void()>;

