#include "Arrow.h"
#include "SDLApplication.h"
#include "PlayState.h"
Arrow::Arrow(PlayState* g, Rectangle b, Vector2D<float> s) :
	MobileObject(g, b, g->getGame()->getTexture(SDLApplication::TextureName::ARROW), s)
{}
Arrow::Arrow(PlayState* g, std::istream& in)
	: MobileObject(g,in,g->getGame()->getTexture(SDLApplication::TextureName::ARROW))
{
	int c;
	if (!(in >> c)) throw "Error al leer parámetros";
	combo = c;
}
bool Arrow::update(float delta)
{
	// Movimiento
	MobileObject::update(delta);
	// se saca el rectangulo de la punta de la flecha para comprobar colisiones
	Rectangle tip = Rectangle(Point2D<float>(body.getTopLeftCorner().getX() + (body.getWidth() * 4/5), body.getTopLeftCorner().getY() + (body.getHeight() * 2/3)), body.getWidth()/5, body.getHeight()/3);
	// comprueba si hay colisiones y aumenta el combo en el caso correcto
	if(getState()->checkCollision(tip, combo)) ++combo;
	// Si se sale por la izquierda de la pantalla devuelve false para que el game la destruya
	if (body.getTopLeftCorner().getX() > SDLApplication::WINDOW_WIDTH) {
		getState()->removeSceneObject(listIterator); // Se quita de la lista de sceneobjects
		getState()->addArrows(-1); // Se quita una flecha del PlayState
		return false;
	}
	else return true;
}
void Arrow::Save(std::ostream& out) const
{
	out << "Arrow ";
	MobileObject::Save(out); 
	out << combo << " ";
}