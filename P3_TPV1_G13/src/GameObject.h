#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
// Includes
class GameState;
class SceneObject;
// Clase 
class GameObject
{
protected:
	GameState* game; // Puntero al estado del juego al que pertenece
public:
	GameObject(GameState* g);
	virtual ~GameObject() = default; // Destructora virtual importante
	// Update y Render puramente virtuales, gameobject es una clase abstracta
	virtual void render() const = 0; 
	virtual bool update(float delta) = 0; 
};
#endif // !GAMEOBJECT_H


