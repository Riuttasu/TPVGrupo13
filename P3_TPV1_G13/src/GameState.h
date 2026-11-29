#pragma once
// Includes
#include <list>
// Declaraciones anticipadas
class PlayState;
class GameObject;
class EventHandler;
// Clase principal
class GameState
{
protected:
	// Puntero al juego
	PlayState* game;
	// Lista de objetos del juego
	std::list<GameObject*> gameObjects;
	// Lista de manejadores de eventos del juego
	std::list<EventHandler*> eventHandlers;
public:
	// Creaccion y destruccion
	GameState(); 
	virtual ~GameState(); 
	// Adicion de objetos y eventos
	virtual void addObject(); 
	virtual void addEventListener();
	// Getter
	PlayState* getGame() const { return game; }
	// Otros Metodos
	virtual void render() const;
	virtual void update();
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
