#pragma once
#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
// Includes
class GameState;
class SceneObject;
// Clase 
class GameObject
{
protected:
	GameState* game;
public:
	GameObject(GameState* g);
	virtual ~GameObject() = default; // Destructora virtual importante
	virtual void render() const;
	virtual bool update(float delta) = 0; // Funcion puramente virtual
};
#endif // !GAMEOBJECT_H


