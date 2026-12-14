#include "GameState.h"
#include "PlayState.h"
#include "fileDialog.h"
#include "SDLApplication.h"
#include "Button.h"
// GameState
GameState::GameState(SDLApplication* g) : game(g) {}
GameState::~GameState()
{
	for (GameObject* o : gameObjects) delete o;
}
void GameState::addObject(GameObject* obj)
{
	gameObjects.push_back(obj);
}
void GameState::addEventListener(EventHandler* ev)
{
	eventHandlers.push_back(ev);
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
void GameState::loadFileGame(std::string file)
{
	PlayState* ps = new PlayState(game, file);
	game->pushState(ps);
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
	addObject(new Button(this, Rectangle{ Point2D<float>(285,230),250,60 }, "Nueva partida", [this](){
		// Guarda el playstate nuevo y lo pone en la pila de estados como el primero
		game->replaceState(new PlayState(game));
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,300),250,60 }, "Cargar partida", [this](){
		FileDialog* fd = new FileDialog(this, SAVE_ROOT);
		fd->openFile([this](std::string s) {loadFileGame(s);});
		addObject(fd);
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,390),250,60 }, "Salir", [this]() {
		game->quit();
	}));
}

// PauseState
PauseState::PauseState(SDLApplication* g, PlayState* ps) : GameState(g), lastPlayState(ps)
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
	addObject(new Button(this, Rectangle{ Point2D<float>(285,220),250,55 }, "Reanudar juego", [this]() {
		game->popState();
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,285),250,55 }, "Guardar partida", [this]() {
		FileDialog* fd = new FileDialog(this, SAVE_ROOT);
		fd->saveFile([this](std::string s) {saveGame(s);});
		addObject(fd);
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,350),250,55 }, "Cargar partida", [this]() {
		FileDialog* fd = new FileDialog(this, SAVE_ROOT);
		fd->openFile([this](std::string s) {loadFileGame(s);});
		addObject(fd);
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,425),250,55 }, "Volver al inicio", [this]() {
		game->replaceState(new MainMenuState(game));
	}));
}

void PauseState::saveGame(std::string file)
{
	if (!lastPlayState) throw GameError("No hay playstate del que guardar ?!?!?!");
	lastPlayState->saveGame(file);
}
// EndState
EndState::EndState(SDLApplication* g, int level, int points) : GameState(g)
{
	finalLevel = level;
	finalPoints = points;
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
	// nivel alcanzado
	addObject(new Label(this, Point2D<float>(285, 230), "Nivel alcanzado: " + std::to_string(finalLevel)));
	addObject(new Label(this, Point2D<float>(285, 280), "Puntos conseguidos: " + std::to_string(finalPoints)));
	// puntuacion
	//botones
	addObject(new Button(this, Rectangle{ Point2D<float>(285,360),250,55 }, "Volver al inicio", [this]() {
		game->replaceState(new MainMenuState(game));
	}));
	addObject(new Button(this, Rectangle{ Point2D<float>(285,425),250,55 }, "Salir", [this]() {
		game->quit();
	}));
}
