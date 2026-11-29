#pragma once
#ifndef INFOBAR_H
#include "GameObject.h"
#include <SDL3_ttf/SDL_ttf.h>
#include "SDLApplication.h"
#include <string>
// Declaraciones anticipadas
class PlayState;
// Clase principal
class InfoBar : public GameObject
{
private:
	Rectangle arrows; // Rectangulo de la primera flecha
	TTF_Text* text; // Texto para puntos
	TTF_Font* font; // Fuente
public:
	InfoBar(PlayState* game, TTF_Font* f);
	~InfoBar();
	void render() const override;
	bool update(float delta) override;
};
#endif // !INFOBAR_H



