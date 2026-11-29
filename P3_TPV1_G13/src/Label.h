#pragma once
// Includes
#include <string>
#include <SDL3_ttf/SDL_ttf.h>
#include "SDLApplication.h"
#include "GameObject.h"
#include "vector2D.h"
// Clase principal
class Label : public GameObject
{
private:
	const TTF_Font* font;
	Point2D<float> position;
	TTF_Text* text;
public:
	// Construccion y destruccion
	Label(PlayState* g, Point2D<float> pos, std::string txt, TTF_Font* font);
	~Label();
	// Metodos esenciales
	bool update(float delta) override;
	void render() const override;
};

