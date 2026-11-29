#pragma once
#include <string>
#include "GameObject.h"
#include "vector2D.h"
class Label : public GameObject
{
private:
	Point2D<float> pos;
	std::string text;
public:
	// Construccion y destruccion
	Label(PlayState* g, Point2D<float> pos, std::string txt);
	~Label();
};

