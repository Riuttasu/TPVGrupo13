#ifndef REWARD_H
#define REWARD_H
// Include
#include "MobileObject.h"
#include "rectangle.h"
// Declaraciones anticipadas
class GameState;
// Clase principal
class Reward: public MobileObject
{
public:
	// Tipos de recompensa diferentes
	enum RewardType {
		LEVEL_UP = 0,
		EXTRA_ARROWS
	};
private:
	const int animationTime = 400; // tiempo de la animacion, en milisegundos
	int type; // Tipo de recompensa
	bool shot = false; // Si ha sido disparado
	int animFrame = 0; // frame de la animación
	float accumulatedTime = 0; // tiempo que ha pasado de la animación
public:
	// Constructora 
	Reward(PlayState* g, Rectangle b, Vector2D<float> velY, int type);
	Reward(PlayState* g, std::istream& in);
	// Lógica
	void render() const override;
	bool update(float delta) override;
	bool hit(const Rectangle& obj) override; // detector de colisiones
	void applyEffect(int type); // aplica el efecto correspondiente
	void effectNextLevel(); // si es pasar al siguiente nivel
	void effectExtraArrows(); // si es obtener flechas extra
	// Guardado
	void Save(std::ostream& out) const override;
};
#endif // !REWARD_H


