#include "Balloon.h"
#include "SDLApplication.h"
#include "PlayState.h"

// constructor del globo
Balloon::Balloon(PlayState* g, Rectangle b, Vector2D<float> velY, int color)
	: MobileObject(g,b,g->getGame()->getTexture(SDLApplication::TextureName::BALLOON), velY), color(color)
{
	this->color = color % 7; // por si se introduce un color fuera de rango
	pointsHit = getState()->getBalPoints();
}
Balloon::Balloon(PlayState* g, std::istream& in)
	: MobileObject(g,in, g->getGame()->getTexture(SDLApplication::TextureName::BALLOON))
{
	int c,a,t; bool e;
	if (!(in >> c >> e >> a >> t)) throw "Error al leer parámetros";
	color = c; exploded = e; animFrame = a; accumulatedTime = t;
	pointsHit = getState()->getBalPoints();
}
// render del globo
void Balloon::render() const{
	// el color del globo depende del color que se le pase al constructor
	// la animación de la explosión time 6 frames (0-5) y solo se renderiza si el globo ha sido estallado
	texture->renderFrame(body.to_sdl(), color, animFrame);
}

// update para el movimiento del globo
bool Balloon::update(float delta){
	// si el globo es estallado por una flecha y aún no se ha terminado la animación de la explosión
	if (exploded) { // si explota no se mueve
		// se cuenta el tiempo
		accumulatedTime += delta;
		// si ha pasado el tiempo de un frame
		if (accumulatedTime >= animationTime / 5) { 
			accumulatedTime = 0; // se reinicia el contador
			if (animFrame < 5) animFrame++; // si no se ha llegado al ultimo frame se avanza
			// si se ha llegado al ultimo frame se destruye
			else
			{
				getState()->removeSceneObject(listIterator); // Se quita de la lista de sceneobjects
				return false;
			} 
		}
	}
	else {
		// Movimiento
		MobileObject::update(delta);
		// si el globo se sale de la pantalla
		if (body.getTopLeftCorner().getY() + body.getHeight() < 0) {
			getState()->removeSceneObject(listIterator); // Se quita de la lista de sceneobjects
			return false; // el globo ha salido de la pantalla
		}
	}
	return true;
}

// detector de colisiones
bool Balloon::hit(const Rectangle& obj)
{
	if (!exploded && obj.hasIntersection(body)){
		exploded = true;
		return true;
	}
	return false;
}
void Balloon::Save(std::ostream& out) const
{
	out << "Balloon ";
	MobileObject::Save(out);
	out << color << " " << exploded << " " << animFrame << " " << accumulatedTime << "";
}