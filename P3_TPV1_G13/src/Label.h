#ifndef LABEL_H
#define LABEL_H

// Includes
#include <string>
#include <SDL3_ttf/SDL_ttf.h>
#include "GameObject.h"
#include "vector2D.h"
// Clase principal
class Label : public GameObject
{
private:
	Point2D<float> position;
	TTF_Text* text;
public:
	// Construccion y destruccion
	Label(GameState* g, Point2D<float> pos, std::string txt);
	~Label();
	// Metodos esenciales
	bool update(float delta) override;
	void render() const override;
};
#endif // !LABEL_H