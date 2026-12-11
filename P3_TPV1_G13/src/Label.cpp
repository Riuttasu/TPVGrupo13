#include "Label.h"
#include "SDLApplication.h"
Label::Label(GameState* g, Point2D<float> pos, std::string txt)
	: GameObject(g), position(pos)
{
	text = TTF_CreateText(g->getGame()->getEngine(), g->getGame()->getFont(), txt.c_str(), 0);
}
Label::~Label()
{
	TTF_DestroyText(text); // Destruye el texto
}
bool Label::update(float delta)
{
	return true; // No tiene condicion de destruccion
}
void Label::render() const
{
	TTF_DrawRendererText(text, position.getX(), position.getY()); // Dibuja el texto
}
