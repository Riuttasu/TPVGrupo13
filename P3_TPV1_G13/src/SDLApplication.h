#pragma once
// Includes
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <array>
#include "GameErrors.h"
#include "gameStateMachine.h"
#include "texture.h"
// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
// Clase principal
class SDLApplication : private GameStateMachine
{
public:
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;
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
	// Color fondo
	SDL_Color bgColor = SDL_Color(0, 0, 0, 1); // Color del fondo de la ventana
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
