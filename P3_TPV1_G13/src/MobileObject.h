#ifndef MOBILEOBJECT_H
#define MOBILEOBJECT_H
// Includes
#include "SceneObject.h"
#include "rectangle.h"
#include "vector2D.h"
// Declaracion anticipada
class GameState; 
class Texture;
// Clase principal
class MobileObject : public SceneObject
{
protected:
	Vector2D<float> speed; // Velocidad del objeto
public:
	MobileObject(GameState* g,Rectangle b, Texture* t, Vector2D<float> s); // Constructora por parametros dados 
	MobileObject(GameState* g, std::istream& in, Texture* t); // Constructora por archivo
	virtual ~MobileObject() = default; // Destructora virtual
	// Override de metodos puramente virtuales
	bool update(float delta) override; 
	virtual void Save(std::ostream& out) const override; // Para guardar en archivo
};

#endif // !MOBILEOBJECT_H

