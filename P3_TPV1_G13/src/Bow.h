#pragma once
#ifndef BOW_H
#include "SDLApplication.h"
#include "PlayState.h"
#include "SceneObject.h"
#include "rectangle.h"
#include <SDL3/SDL.h>
// Declaraciones anticipadas
class PlayState;
class Bow : public SceneObject, public EventHandler
{
private:
	float vel = 0.25f; // Velocidad de movimiento
	int dirY = 0; // Direccion de movimiento, 1 abajo, -1 arriba, 0 quieto
	int numArrows = 5; // Numero de flechas
	bool strung = false; // Si esta armado o no
public:
	// Constructora y destructora
	Bow(PlayState* game, Rectangle b, int a);
	Bow(PlayState* g, std::istream& in);
	~Bow();
	// Getters
	int GetArrowNum() const { return numArrows; };
	// Setters
	void SetArrowNum(int n) { numArrows = n; };
	// Logica
	void handleEvent(const SDL_Event& event) override;
	bool update(float delta) override;
	void render() const override;
	// Disparo
	void Shoot();
	// Para guardar en archivo
	void Save(std::ostream& out) const override;
};
#define BOW_H
#endif // !BOW_H


