#ifndef ARROW_H
#define ARROW_H
#include "MobileObject.h"
#include "rectangle.h"
#include "vector2D.h"
// Declaraciones anticipadas
class PlayState; 
// Clase principal
class Arrow : public MobileObject
{
private:
	int combo = 1; // Para sumar mas puntos
public:
	// Constructora
	Arrow(PlayState* g, Rectangle b, Vector2D<float> s = Vector2D(0.5f, 0.0f));
	Arrow(PlayState* g, std::istream& in); // Por archivo
	// Logica
	bool update(float delta) override;
	// Para guardar en archivo
	void Save(std::ostream& out) const override;
};
#endif // !ARROW_H


