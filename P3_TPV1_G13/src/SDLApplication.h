#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <array>
#include "gameStateMachine.h"
#include "texture.h"
class SDLApplication : private GameStateMachine
{
public:
	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOON,
		BUTTERFLY,
		NUM_TEXTURES
	};
private:
	// Punteros a cosas SDL
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;
	TTF_Font* font;
	TTF_TextEngine* engine;
public:
	// Constructora y destructora
	SDLApplication();
	~SDLApplication();
	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	// Getters
	TTF_TextEngine* getEngine() const { return engine; }
	// Ejecuta el bucle principal del juego
	void run();
};
inline Texture*
SDLApplication::getTexture(TextureName name) const
{
	return textures[name];
}
