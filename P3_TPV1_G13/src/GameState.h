#pragma once
// Includes
#include <list>
#include <SDL3/SDL.h>
// Declaraciones anticipadas
class SDLApplication;
class GameObject;
class EventHandler;
// Clase principal
class GameState
{
protected:
	// Puntero al juego
	SDLApplication* game;
	// Lista de objetos del juego
	std::list<GameObject*> gameObjects;
	// Lista de manejadores de eventos del juego
	std::list<EventHandler*> eventHandlers;
public:
	// Creaccion y destruccion
	GameState(); 
	virtual ~GameState() = default;
	virtual void onEnter() = 0; // Al cargar el estado
	// Adicion de objetos y eventos
	virtual void addObject(); 
	virtual void addEventListener();
	// Getter
	SDLApplication* getGame() const { return game; }
	// Otros Metodos
	virtual void render() const;
	virtual void update(float delta) = 0;
	virtual void handleEvent();
};
class MainMenuState : public GameState
{

};
class PauseState : public GameState
{

};
class EndState : public GameState
{

};
