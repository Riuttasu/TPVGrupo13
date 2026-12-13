#pragma once
// Includes
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <array>
#include "GameErrors.h"
#include "gameStateMachine.h"
#include "texture.h"
// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 3.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
// Clase principal
class SDLApplication : private GameStateMachine
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;
	// para poder salir del juego
	void quit(){ exit = true; }
	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOON,
		BUTTERFLY,
		REWARD,
		MENU_BG,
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
	// Manejo de tiempo
	uint64_t startTime, frameTime = 0;
	// bandera rompe el bucle
	bool exit = false;
public:
	using GameStateMachine::pushState;
	using GameStateMachine::replaceState;
	using GameStateMachine::popState;
	// Constructora y destructora
	SDLApplication();
	~SDLApplication();
	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	// Getters
	SDL_Window* getWindow() const { return window; }
	SDL_Renderer* getRenderer() const { return renderer; }
	TTF_TextEngine* getEngine() const { return engine; }
	TTF_Font* getFont() const { return font; }
	// Setters
	void setBackgroundColor(SDL_Color color); // Cambia el fondo de la ventana
	// Ejecuta el bucle principal del juego
	void run();
};
inline Texture*
SDLApplication::getTexture(TextureName name) const
{
	return textures[name];
}
