#pragma once
#ifndef GAME_H
#define GAME_H

#include <fstream>
#include <list>
#include <format>
#include <random> // para generar valores aleatorios
#include "GameState.h"
#include "vector2D.h"
#include "rectangle.h"
// Objetos

// Declaraciones anticipadas
class GameObject;
class SceneObject;
class fileDialog;
class Bow;
class InfoBar;
/**
 * Clase principal del juego.
 */
class PlayState : public GameState
{
public:
	// Tamano de objetos
	static constexpr int ARROW_WIDTH = 45, ARROW_HEIGHT = 22;
	static constexpr int BOW_WIDTH = 80, BOW_HEIGHT = 100;
	static constexpr int BALLOON_WIDTH = 60, BALLOON_HEIGHT = 90;
	static constexpr int BUTTERFLY_WIDTH = 32, BUTTERFLY_HEIGHT = 32;
	static constexpr int REWARD_WIDTH = 40, REWARD_HEIGHT = 20;
	// ints aleatorios
	int randomInt(int min, int max) { return std::uniform_int_distribution<int>(min, max)(randomGen); }
private:
	// Bucle principal
	void update(float delta) override;
	void onEnter() override;
	void handleEvent(const SDL_Event& event) override;
	int level;
	int points = 0; // Puntos
	int arrowsOnScreen = 0; // Numero actual de flechas en pantalla
	bool levelUpRequested = false;
	// spawn 
	void addBalloonLogic(float delta); // Spawn de globos
	void spawnButterflies(); // Spawnea el número de mariposas dadas por el nivel 
	void spawnReward(Point2D<float> pos, int type); // Spawnea el reward con el tipo dado
	// Generador de aleatorios
	std::mt19937_64 randomGen;
	// valores de probablidad
	const int rewardProb = 70;
	// Elementos del juego
	Bow* bow = nullptr; // Arco
	InfoBar* infobar = nullptr; // InfoBar
	std::list<SceneObject*> objects; // Lista polimorfica de objetos
	// Variables cambiadas por archivo
	int maxArrows = 5; // Numero maximo de flechas
	int balloonDelay = 1000; // Tiempo entre globos
	int balloonPoints = 10; // Numero de puntos por globo
	float balloonSpeed = 0.03f; // Velocidad globos
	int butterflies = 0; // Numero mariposas 
	int goal = 0; // Puntos a los que llegar
public:
	// Constructora y destructora
	PlayState(SDLApplication* g);
	PlayState(SDLApplication* g, std::string file);
	~PlayState();
	// Getters
	int getArrows() const; // Obtiene el numero de flechas
	int getBalPoints() const { return balloonPoints; }
	int getPoints() const { return points; }
	// Añadir
	void addPoints(int delta); // Añade puntos
	void addArrows(int delta); // Añade flechas
	void addExtraArrows(int n); // añade flechas a bow
	void addSceneObject(SceneObject* obj); // anade un objeto de escena
	void requestReward(Point2D<float> pos); // pide una recompensa y se encarga de la aletoriedad
	// Destruye un objeto 
	void removeSceneObject(std::list<SceneObject*>::iterator it);
	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect, int combo) ;
	// Niveles
	void requestNextLevel() { levelUpRequested = true; }; // para si una recompensa quiere pasar de nivel
	bool nextLevel(); // Comprueba si hay siguiente nivel, si hay, lo carga
	void loadLevel(std::string filename); // Cargar nivel de archivo
	// Guardar y cargar partida
	void saveGame(std::string file) const; // Guardar partida
	void loadGame(std::string file); // Cargar partida
};



#endif // GAME_H
