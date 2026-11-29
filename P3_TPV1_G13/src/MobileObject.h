#pragma once
#ifndef MOBILEOBJECT_H
#define MOBILEOBJECT_H
// Includes
#include "SceneObject.h"
#include "rectangle.h"
// Declaracion anticipada
class PlayState; 
class Texture;
// Clase principal
class MobileObject : public SceneObject
{
protected:
	Vector2D<float> speed;
public:
	MobileObject(PlayState* g,Rectangle b, Texture* t, Vector2D<float> s);
	MobileObject(PlayState* g, std::istream& in, Texture* t);
	virtual ~MobileObject() = default; // Destructora virtual
	bool update(float delta) override;
	virtual void Save(std::ostream& out) const override; // Para guardar en archivo
};

#endif // !MOBILEOBJECT_H

