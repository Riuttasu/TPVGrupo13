#include "InfoBar.h"
#include "PlayState.h"

InfoBar::InfoBar(GameState* g) : GameObject(g)
{ 
	arrows = Rectangle(Point2D<float>(game->getGame()->WINDOW_WIDTH / 15, game->getGame()->WINDOW_HEIGHT / 30),
		45, 22);
	text = TTF_CreateText(g->getGame()->getEngine(), g->getGame()->getFont(), "0", 0);
}
InfoBar::~InfoBar()
{
	TTF_DestroyText(text);
}
void InfoBar::render() const 
{
	// Flechas
	Texture* arrowTexture = game->getGame()->getTexture(SDLApplication::TextureName::ARROW);
	if (arrowTexture)
	{
		for (int i = 0;i < static_cast<PlayState*>(game)->getArrows();++i)
		{
			// Creacion del rectangulo donde estara la flecha
			Point2D<float> arrowTopLeft = arrows.getTopLeftCorner() + Point2D<float>(i*arrows.getWidth(),0);
			Rectangle arrowRect = Rectangle(arrowTopLeft,arrows.getWidth(),arrows.getHeight());
			// Render
			arrowTexture->renderFrame(arrowRect.to_sdl(), 0, 0,90.0);
		}
	}
	// Texto
	TTF_DrawRendererText(text, game->getGame()->WINDOW_WIDTH - 40, 0);
}
bool InfoBar::update(float delta) { 
	TTF_SetTextString(text, std::to_string(static_cast<PlayState*>(game)->getPoints()).c_str(), 0);
	return true; 
}