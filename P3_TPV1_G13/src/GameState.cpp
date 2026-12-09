#include "GameState.h"
#include "SDLApplication.h"
#include "PlayState.h"
#include "Button.h"
// GameState
GameState::GameState(SDLApplication* g) : game(g) {}
GameState::~GameState()
{
	for (GameObject* o : gameObjects) delete o;
	// TODO delete de eventlisteners
}
void GameState::addObject(GameObject* obj)
{
	gameObjects.push_back(obj);
}
void GameState::addEventListener(EventHandler* ev)
{
	eventHandlers.push_back(ev);
	// TODO enlazar a gameobjects
}
void GameState::removeEventListener(EventHandler* ev)
{
	eventHandlers.remove(ev);
}
void GameState::update(float delta)
{
	for (auto it = gameObjects.begin(); it != gameObjects.end();)
	{
		if (!(*it)->update(delta)) {
			auto newIt = next(it); // Se guarda el siguiente iterador a este 
			// El objeto ha muerto y nosotros lo hemos matado
			delete* it;
			gameObjects.erase(it);
			// El iterador va al siguiente
			it = newIt;
		}
		else ++it;
	}
}
void GameState::render() const {
	for (GameObject* object : gameObjects)
		object->render();
}
void GameState::handleEvent(const SDL_Event& event) {
	for (EventHandler* handler : eventHandlers)
		handler->handleEvent(event);
}

// MainMenuState
MainMenuState::MainMenuState(SDLApplication* g) : GameState(g)
{
	onEnter();
}
MainMenuState::~MainMenuState() 
{
}
void MainMenuState::render()const
{
	if (game) {
		Texture* bgTexture = game->getTexture(SDLApplication::TextureName::MENU_BG);
		if (bgTexture) {
			bgTexture->render(); // se pinta el fondo, sin argumentos ocupa toda la pantalla
		}
	}
	GameState::render(); // se pinta el resto de cosas
}
void MainMenuState::onEnter()
{
	addObject(new Button(this, Rectangle{ Point2D<float>(100,100),100,50 }, "Empezar", [this]() {
		game->replaceState(new PlayState(game));}));
}

// PauseState
PauseState::PauseState(SDLApplication* g) : GameState(g)
{
	onEnter();
}
PauseState::~PauseState() 
{

}
void PauseState::render()const
{
	if (game) {
		Texture* bgTexture = game->getTexture(SDLApplication::TextureName::MENU_BG);
		if (bgTexture) {
			bgTexture->render(); // se pinta el fondo, sin argumentos ocupa toda la pantalla
		}
	}
	GameState::render(); // se pinta el resto de cosas
}
void PauseState::onEnter()
{
	addObject(new Button(this, Rectangle{ Point2D<float>(100,100),100,50 }, "Volver", [this]() {
		game->popState();}));
}

// EndState
EndState::EndState(SDLApplication* g) : GameState(g)
{
	onEnter();
}
EndState::~EndState()
{

}
void EndState::render()const
{
	if (game) {
		Texture* bgTexture = game->getTexture(SDLApplication::TextureName::MENU_BG);
		if (bgTexture) {
			bgTexture->render(); // se pinta el fondo, sin argumentos ocupa toda la pantalla
		}
	}
	GameState::render(); // se pinta el resto de cosas
}
void EndState::onEnter()
{

}
