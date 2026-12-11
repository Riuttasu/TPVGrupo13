#pragma once
#ifndef INFOBAR_H
#include <SDL3_ttf/SDL_ttf.h>
#include "SDLApplication.h"
#include "GameObject.h"
#include "rectangle.h"
#include <string>
// Declaraciones anticipadas
class GameState; class PlayState;
// Clase principal
class InfoBar : public GameObject
{
private:
	PlayState* playState; // Puntero para conseguir informacion de playstate (flechas y puntos)
	Rectangle arrows; // Rectangulo de la primera flecha
	TTF_Text* text; // Texto para puntos
public:
	// Constructora y destructora
	InfoBar(GameState* game, PlayState* ps);
	~InfoBar();
	// Logica
	void render() const override;
	bool update(float delta) override;
};
#endif // !INFOBAR_H



