#include "Label.h"
Label::Label(PlayState* g, Point2D<float> pos, std::string txt, TTF_Font* font)
	: GameObject(g), position(pos), font(font)
{
	text = TTF_CreateText(g->getGame()->getEngine(), font, txt.c_str(), 0);
}
Label::~Label()
{
	TTF_DestroyText(text);
}
bool Label::update(float delta)
{
	return true; // No tiene condicion de destruccion
}
void Label::render() const
{
	TTF_DrawRendererText(text, position.getX(), position.getY());
}
