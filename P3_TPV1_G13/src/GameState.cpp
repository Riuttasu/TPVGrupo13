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
			delete* it;
			gameObjects.erase(it);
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
void EndState::onEnter()
{

}
