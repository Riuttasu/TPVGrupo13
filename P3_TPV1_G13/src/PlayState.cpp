#include "PlayState.h"
using namespace std;
// Includes
#include <string>
#include <sstream>
#include <algorithm>
#include "GameErrors.h"
#include <SDL3_image/SDL_image.h> // SDL
#include <SDL3_ttf/SDL_ttf.h>
// Objetos
#include "Butterfly.h"
#include "Bow.h"
#include "Arrow.h"
#include "Balloon.h"
#include "Reward.h"
#include "InfoBar.h"
#include "rectangle.h"
#include "texture.h"

PlayState::PlayState(SDLApplication* g)
	: GameState(g),  points(0), level(1), randomGen(random_device{}())
{
	// Lee archivo para inicializar valores de archivo si existe el nivel 1
	loadLevel(string(LEVEL_ROOT) + to_string(level) + ".txt"s);
	// creacion de los objetos del juego
	bow = new Bow(this, Rectangle(Point2D<float>(SDLApplication::WINDOW_WIDTH / 15, SDLApplication::WINDOW_HEIGHT / 2), BOW_WIDTH, BOW_HEIGHT), maxArrows);
	addSceneObject(bow); // Lo añade a la lista de objetos
	spawnButterflies();
	infobar = new InfoBar(this,this); GameState::addObject(infobar);
}
PlayState::PlayState(SDLApplication* g, std::string file)
	: GameState(g), points(0)
{
	loadGame(file);
}
PlayState::~PlayState()
{
	for (auto it = objects.begin(); it != objects.end();++it) *it = nullptr;
}
void PlayState::onEnter()
{

}

void
PlayState::update(float delta)
{
	// Comprueba el objetivo o si se ha pedido pasar de nivel
	if (points >= goal || levelUpRequested) {
		levelUpRequested = false;
		if (!nextLevel()) game->replaceState(new EndState(game, level, points)); // Si no hay siguiente nivel acaba el juego
	}
	// Si se ha quedado sin flechas
	if (getArrows() == 0 && arrowsOnScreen == 0) game->replaceState(new EndState(game, level, points)); 
	// Gamestate delega el update a la lista de gameobjects
	GameState::update(delta);
	// generacion de globos
	addBalloonLogic(delta);
}
void
PlayState::addBalloonLogic(float delta)
{
	static float timeLastBalloon = 0; // Static hace que mantenga el valor entre las llamadas
	timeLastBalloon += delta;
	if (timeLastBalloon >= balloonDelay) {
		timeLastBalloon = 0; // Reinicia el timer
		// Variables random del globo a spawnear
		int posX = uniform_int_distribution<int>(SDLApplication::WINDOW_WIDTH / 3, SDLApplication::WINDOW_WIDTH - 100)(randomGen); // posicion aleatoria entre 1/3 y el fin (con margen)
		int color = uniform_int_distribution<int>(0, 6)(randomGen); // color aleatorio entre 0 y 6
		Vector2D<float> velY(0, -uniform_real_distribution<float>(balloonSpeed-0.1, balloonSpeed+0.1)(randomGen)); 
		// Mete el globo en el juego
		addSceneObject(new Balloon(this,Rectangle(Point2D<float>(posX, SDLApplication::WINDOW_HEIGHT),BALLOON_WIDTH,BALLOON_HEIGHT), velY,color));
	}
}

void
PlayState::addSceneObject(SceneObject* obj)
{
	objects.push_back(obj);
	obj->setIterator(prev(objects.end()));
	GameState::addObject(obj);
}
void 
PlayState::addArrows(int delta) {
	arrowsOnScreen += delta;
}
// añade flechas en el propio bow
void
PlayState::addExtraArrows(int n) {
	bow->addArrows(n);
}
void 
PlayState::removeSceneObject(list<SceneObject*>::iterator it)
{
	objects.erase(it);
}
void
PlayState::spawnButterflies()
{
	for (int i = 0;i < butterflies;++i)
	{ 
		// Randoms
		Point2D<float> pos(uniform_real_distribution<float>(SDLApplication::WINDOW_WIDTH/5, SDLApplication::WINDOW_WIDTH-BUTTERFLY_WIDTH)(randomGen), uniform_real_distribution<float>(BUTTERFLY_HEIGHT, SDLApplication::WINDOW_HEIGHT-BUTTERFLY_HEIGHT)(randomGen));
		Vector2D<float> vel(uniform_real_distribution<float>(-0.03,0.03)(randomGen),uniform_real_distribution<float>(-0.03, 0.03)(randomGen));
		int type = uniform_int_distribution<int>(0, 4)(randomGen);
		// Añade la mariposa
		addSceneObject(new Butterfly(this, Rectangle(pos, BUTTERFLY_WIDTH, BUTTERFLY_HEIGHT), vel, type));
	}
}
int
PlayState::getArrows() const
{
	if (bow) return bow->GetArrowNum();
	else throw GameError("No hay arco del que sacar flechas");
}
void
PlayState::addPoints(int delta)
{
	points += delta;
}
void
PlayState::requestReward(Point2D<float> pos) {
	int currentRes = randomInt(1, 100); // se genera un número entre 0 y 100
	if (currentRes <= rewardProb) { // si el número es menor que el porcentaje de probabilidad, se genera reward
		int randomType = randomInt(0, 1); // se decide aleatoriamente qué tipo recompensa
		spawnReward(pos, randomType);
	}
}
void
PlayState::spawnReward(Point2D<float> pos, int type) {
	try { addSceneObject(new Reward(this, Rectangle(pos, REWARD_WIDTH,REWARD_HEIGHT), Vector2D<float>(0,0.1f), type)); }
	catch (...) { throw GameError("Tipo invalido o error al spawnear recompensa"); }
}
bool
PlayState::checkCollision(const Rectangle& rect,int combo = 0)
{
	// comprueba si hay algún objeto que colisione con el rectangulo dado
	for (SceneObject* o : objects){
		if (o->hit(rect)) {
			points += o->getPoints() * combo; // Suma los puntos si el objeto dado tiene que darlos al ser colisionado
			return true; // Devuelve true
		}
	}
	return false; // si no hay colisiones
}
void
PlayState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_0) spawnReward(Point2D<float>(SDLApplication::WINDOW_WIDTH/2,SDLApplication::WINDOW_HEIGHT/2),1); // Hack super guay para conseguir puntos
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) game->pushState(new PauseState(game,this));
	else GameState::handleEvent(event);
}
bool
PlayState::nextLevel()
{
	if (!ifstream(string(LEVEL_ROOT) + to_string(level + 1) + ".txt"s)) return false; // No existe el siguiente nivel
	// Limpieza de objetos antiguos
	while (!objects.empty()) {
		SceneObject* o = objects.front();
		removeSceneObject(o->getIterator());
		gameObjects.remove(o);
		delete o;
	}
	// Carga el nivel
	++level;
	loadLevel(string(LEVEL_ROOT) + to_string(level) + ".txt"s);
	// Cambia variables a valor inicial
	points = 0;
	arrowsOnScreen = 0;
	// Añade nuevos objetos
	spawnButterflies();
	bow = new Bow(this, Rectangle(Point2D<float>(SDLApplication::WINDOW_WIDTH / 15, SDLApplication::WINDOW_HEIGHT / 2), BOW_WIDTH, BOW_HEIGHT), maxArrows);
	addSceneObject(bow); // Lo añade a la lista de objetos
	return true;
}
void
PlayState::loadLevel(string filename)
{
	// Busca un archivo con ese nombre, si no hay tira exception
	ifstream loadedLevel(filename);
	if (!loadedLevel) throw FileNotFoundError(filename);
	// Abre la lectura de archivo
	istream& in(loadedLevel);
	//Lectura de archivo
	string line = "";
	int linenum = 1;
	// Variable fondo
	SDL_Color bgColor;
	// Lee linea por linea hasta quedarse sin archivo
	while (getline(loadedLevel,line))
	{
		// Si es un comentario nos dejamos de movidas, continue para no sumar la linea dos veces
		if (line.empty() || line[0] == '#') { linenum++; continue; }
		// palabras clave
		istringstream streamline(line);
		string word;
		streamline >> word;
		if (word == "arrows") {
			streamline >> maxArrows;
			if (maxArrows < 0) throw FileFormatError("Numero de flechas fuera de rango", linenum, filename);
		}
		else if (word == "baldelay") {
			streamline >> balloonDelay;
			if (balloonDelay < 0) throw FileFormatError("Delay de globos fuera de rango", linenum, filename);
		}
		else if (word == "bgcolor") {
			int r = -1, g = -1, b = -1;
			streamline >> r >> g >> b;
			if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255) throw FileFormatError("Color de fondo fuera de rango", linenum, filename);
			else {
				bgColor = SDL_Color(r, g, b, 1); game->setBackgroundColor(bgColor);
			}
		}
		else if (word == "balpoints") {
			streamline >> balloonPoints;
			if (balloonPoints < 0) throw FileFormatError("Numero de flechas fuera de rango", linenum, filename);
		}
		else if (word == "balspeed") {
			streamline >> balloonSpeed;
			if (balloonSpeed < 0) throw FileFormatError("Velocidad de globos fuera de rango", linenum, filename);
		}
		else if (word == "butterflies") {
			streamline >> butterflies;
			if (butterflies < 0) throw FileFormatError("Numero de mariposas fuera de rango", linenum, filename);
		}
		else if (word == "goal") {
			streamline >> goal;
			if (goal < 0) throw FileFormatError("Goal fuera de rango", linenum, filename);
		}
		else throw FileFormatError("Mal formato de archivo, palabra clave inesperada", linenum, filename);
		// Si se ha parseado algo mal
		if (in.fail()) throw FileFormatError("Mal formato de archivo, conversion fallida", linenum,filename);
		linenum++;
	}
	std::cout << "Nivel " << level << " cargado, objetivo: " << goal << endl;
}
void
PlayState::saveGame(std::string file) const
{
	// ostream crea el archivo si no existe, o lo limpia si si
	ofstream savefile(file);
	if (!savefile.is_open()) throw FileNotFoundError(file);
	// Encabezado con datos globales
	savefile << level << " " << points << " " << bow->GetArrowNum() << " " << endl;
	savefile << randomGen << endl;
	// Lista sceneobjects
	for (SceneObject* o : objects) {
		o->Save(savefile); savefile << endl;
	}
}
void 
PlayState::loadGame(std::string file)
{
	arrowsOnScreen = 0; // Resetea las flechas en pantalla
	// Abre el archivo
	ifstream savefile(file);
	if (!savefile) throw FileNotFoundError(file);
	// Variables lectura
	int linenum = 1; string line = ""; 
	// Variables temporales
	int arrowLoad; Bow* bowLoad = nullptr;
	list<SceneObject*> objLoad; 
	try {
		// Dos primeras lineas siembre debe haber
		if (!(savefile >> level >> points >> arrowLoad)) throw "Error al leer encabezado con parámetros";
		++linenum;
		if (!(savefile >> randomGen)) throw "Error al leer semilla";
		++linenum;
		// Lista de objetos
		getline(savefile, line); // Para quitar \n
		while (getline(savefile, line))
		{
			// palabra clave dice que objeto es
			istringstream streamline(line);
			string obj;
			streamline >> obj;
			// Diferenciación
			if (obj == "Bow") {
				bowLoad = new Bow(this, streamline);
				objLoad.push_back(bowLoad);
			}
			else if (obj == "Arrow") {
				objLoad.push_back(new Arrow(this, streamline));
				arrowsOnScreen++; // Añade flecha en pantalla
			}
			else if (obj == "Balloon") {
				objLoad.push_back(new Balloon(this, streamline));
			}
			else if (obj == "Butterfly") {
				objLoad.push_back(new Butterfly(this, streamline));
			}
			else if (obj == "Reward") {
				objLoad.push_back(new Reward(this, streamline));
			}
			else throw "Objeto de tipo desconocido";
			++linenum;
		}
		loadLevel(string(LEVEL_ROOT) + to_string(level) + ".txt"s);
		// Si todo ha salido bien
		for (GameObject* o : gameObjects) delete o; // Liberación de memoria antigua
		gameObjects.clear();
		// Se sobreescribe con la nueva
		objects.clear();
		for (SceneObject* o : objLoad) addSceneObject(o); // Se añaden a la lista 
		if (bowLoad) bow = bowLoad; else throw "Falta arco bro";
		// Infobar
		infobar = new InfoBar(this,this);
		addObject(infobar);
	}
	catch (const char* w){
		for (SceneObject* o : objLoad) delete o; // Liberación de la memoria
		throw FileFormatError(w, linenum, string(SAVE_ROOT) + "saved.txt");
	}
}
