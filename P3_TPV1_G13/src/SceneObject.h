#ifndef SCENEOBJECT_H
#define SCENEOBJECT_H
// Includes
#include <list>
#include "GameObject.h"
#include "rectangle.h"
// Declaraciones anticipadas
class Texture; class PlayState;
// Clase principal
class SceneObject: public GameObject
{
protected:
	// Iterador que indica al objeto en que posicion de la lista de playstate está
	// Cuando se borre el objeto en medio de la ejecución se borra dicho iterador
	std::list<SceneObject*>::iterator listIterator; 
	Rectangle body; // Rectangulo en el que va a ser renderizado
	Texture* texture; // Textura a renderizar
	int pointsHit = 0; // Puntos por ser colisionado
public:
	// Constructora y destructora
	SceneObject(GameState* g, Rectangle b, Texture* t);
	SceneObject(GameState* g, std::istream& in, Texture* t); // Constructora por archivo
	virtual ~SceneObject() = default; // Destructora virtual
	// Render
	void render() const override;
	// Getters
	int getPoints() const { return pointsHit; } // Getter de los puntos por ser colisionado
	PlayState* getState() const; // Getter del estado del juego al que pertenece con cast a Playstate
	std::list<SceneObject*>::iterator getIterator() const { return listIterator; } 
	// Setters
	void setIterator(std::list<SceneObject*>::iterator it) { listIterator = it; } 
	// Otros metodos
	virtual bool hit(const Rectangle& c); // Para comprobar colisiones
	virtual void Save(std::ostream& out) const; // Para guardar en archivo

};
#endif // !SCENEOBJECT_H


