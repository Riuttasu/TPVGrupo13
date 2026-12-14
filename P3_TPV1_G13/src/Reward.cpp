#include "Reward.h"
#include "SDLApplication.h"
#include "PlayState.h"

// constructor 
Reward::Reward(PlayState* g, Rectangle b, Vector2D<float> velY, int type)
	: MobileObject(g, b, g->getGame()->getTexture(SDLApplication::TextureName::REWARD), velY), type(type)
{
	this->type = type % 2; // por si se introduce un tipo fuera de rango
}
Reward::Reward(PlayState* g, std::istream& in)
	: MobileObject(g, in, g->getGame()->getTexture(SDLApplication::TextureName::REWARD))
{
	int c, a, t; bool s;
	if (!(in >> c >> s >> a >> t)) throw "Error al leer parámetros";
	type = c; shot = s; animFrame = a; accumulatedTime = t;
}
// render 
void Reward::render() const {
	texture->renderFrame(body.to_sdl(), type, animFrame);
}

// update 
bool Reward::update(float delta) {
	if (!shot) { // actúa normalmente si no ha sido golpeada
		// movimiento
		MobileObject::update(delta);
		// animación de rotación
		accumulatedTime += delta; // se cuenta el tiempo
		if (accumulatedTime >= animationTime / 8) { // si ha pasado el tiempo de un frame
			accumulatedTime = 0; // se reinicia el contador
			if (animFrame == 7) animFrame = 0; // Si se ha llegado al último frame se reinicia
			else animFrame++; // Se pasa al siguiente frame
		}
		// si se sale de la pantalla
		if (body.getTopLeftCorner().getY() > SDLApplication::WINDOW_HEIGHT) {
			getState()->removeSceneObject(listIterator); // Se quita de la lista de sceneobjects
			return false;
		}
	}
	else {
		// si ha sido golpeado se destruye
		getState()->removeSceneObject(listIterator); // Se quita de la lista de sceneobjects
		return false;
	}
	return true;
}

bool Reward::hit(const Rectangle& obj)
{
	if (!shot && obj.hasIntersection(body)) {
		shot = true;
		applyEffect(type);
		return true;
	}
	return false;
}

void Reward::applyEffect(int type) {
	switch (type) { // efecto depende del tipo
		case 0: effectNextLevel(); break;
		case 1: effectExtraArrows(); break;
		default: break;
	}
}
void Reward::effectNextLevel() {
	getState()->requestNextLevel(); // pide pasar de nivel
}
void Reward::effectExtraArrows() {
	getState()->addExtraArrows(3); // añade 3 flechas
}

void Reward::Save(std::ostream& out) const
{
	out << "Reward ";
	MobileObject::Save(out);
	out << type << " " << shot << " " << animFrame << " " << accumulatedTime << "";
}