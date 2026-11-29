#pragma once
#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
// Includes
#include "PlayState.h"
// Declaración anticipada
class PlayState;
// Clase 
class GameObject
{
protected:
	PlayState* game;
public:
	GameObject(PlayState* g);
	virtual ~GameObject() = default; // Destructora virtual importante
	virtual void render() const;
	virtual bool update(float delta) = 0; // Funcion puramente virtual
};
#endif // !GAMEOBJECT_H


