#ifndef GAMESTATE_H
#define GAMESTATE_H

// Includes
#include <list>
#include <string>
#include <SDL3/SDL.h>
// Declaraciones anticipadas
class SDLApplication;
class GameObject;
class EventHandler;
class PlayState;
// Clase principal
class GameState
{
protected:
	// Constantes
	static constexpr const char* LEVEL_ROOT = "../assets/levels/";
	static constexpr const char* SAVE_ROOT = "../assets/";
	// Puntero al juego
	SDLApplication* game;
	// Lista de objetos del juego
	std::list<GameObject*> gameObjects;
	// Lista de manejadores de eventos del juego
	std::list<EventHandler*> eventHandlers;
	virtual void onEnter() = 0; // Al cargar el estado
	void loadFileGame(std::string file); // Carga un playstate desde archivo
public:
	// Creaccion y destruccion
	GameState(SDLApplication* g); 
	virtual ~GameState();
	// Adicion de objetos y eventos
	virtual void addObject(GameObject* obj); 
	virtual void addEventListener(EventHandler* ev);
	void removeEventListener(EventHandler* ev);
	// Getter
	SDLApplication* getGame() const { return game; }
	// Otros Metodos
	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& event);
};
class MainMenuState : public GameState
{
private:
	void onEnter() override; // Al cargar el estado
public:
	// Constructora y destructora
	MainMenuState(SDLApplication* g);
	~MainMenuState();
	void render() const override; // para poder poner el fondo
};
class PauseState : public GameState
{
private:
	PlayState* lastPlayState; // El playstate anterior para guardar
	void onEnter() override; // Al cargar el estado
public:
	// Constructora y destructora
	PauseState(SDLApplication* g, PlayState* lastPlayState = nullptr);
	~PauseState();
	void render() const override; // para poder poner el fondo
	void saveGame(std::string file);
};
class EndState : public GameState
{
private:
	int finalLevel = 1; // nivel alcanzado
	int finalPoints = 0; // puntos obtenidos
	void onEnter() override; // Al cargar el estado
public:
	// Constructora y destructora
	EndState(SDLApplication* g, int level = 1, int points = 0);
	~EndState();
	void render() const override; // para poder poner el fondo
};

#endif // !GAMESTATE_H