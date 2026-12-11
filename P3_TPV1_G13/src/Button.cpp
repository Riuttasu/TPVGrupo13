#include "Button.h"
#include "SDLApplication.h"
#include "GameState.h"
Button::Button(GameState* g, Rectangle pos, std::string txt,Callback func)
	: Label(g, Point2D<float>(pos.getTopLeftCorner().getX() + pos.getWidth() / 10, pos.getTopLeftCorner().getY() + pos.getHeight()/4), txt), boundingBox(pos.to_sdl()), hover(false)
{
	// Conectamos el handleEvent con el Game
	funcs.push_back(func);
	game->addEventListener(this);
}
Button::~Button()
{
	game->removeEventListener(this);
}
bool
Button::update(float delta)
{
	SDL_FPoint  point;
	SDL_GetMouseState(&point.x, &point.y);

	// Comprueba si el ratón está sobre el rectángulo
	hover = SDL_PointInRectFloat(&point, &boundingBox);
	// No tiene condicion de destruccion
	return true;
}
void Button::connect(Callback func) {
	funcs.push_back(func);
}
void
Button::render() const
{
	// Fija el color del rectángulo dependiendo de si el ratón está sobre él
	int r = 0, b = 255;

	if (hover) std::swap(r, b);

	SDL_SetRenderDrawColor(game->getGame()->getRenderer(), r, 0, b, 225);

	// Rellena el rectángulo con el color fijado
	SDL_RenderFillRect(game->getGame()->getRenderer(), &boundingBox);

	// Restablece el color de fondo (para el SDL_RenderClear)
	SDL_SetRenderDrawColor(game->getGame()->getRenderer(), 0, 0, 0, 225);
	// Render del texto
	Label::render();
}

void
Button::handleEvent(const SDL_Event& event)
{
	// Evento de pulsación de un botón del ratón (y botón izquierdo)
	// (véase https://wiki.libsdl.org/SDL3/SDL_MouseButtonEvent)
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
		&& event.button.button == SDL_BUTTON_LEFT) {
		// Posición del ratón cuando se pulsó
		SDL_FPoint point{ event.button.x, event.button.y };

		// Función que comprueba si un punto está en un rectángulo
		// (véase https://wiki.libsdl.org/SDL3/SDL_PointInRectFloat)
		if (SDL_PointInRectFloat(&point, &boundingBox))
			emit();
	}
}

void
Button::emit()
{
	for (Callback c : funcs) c();
}
