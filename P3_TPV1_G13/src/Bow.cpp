#include "Bow.h"
#include "Arrow.h"
#include "SDLApplication.h"
#include "PlayState.h"
Bow::Bow(PlayState* g, Rectangle b, int a) :
	SceneObject(g,b,g->getGame()->getTexture(SDLApplication::TextureName::BOW)), numArrows(a)
{
	game->addEventListener(this);
}
Bow::Bow(PlayState* g, std::istream& in)
	: SceneObject(g,in, g->getGame()->getTexture(SDLApplication::TextureName::BOW))
{
	float v; int n; bool s;
	if (!(in >> v >> n >> s)) throw "Error al leer parámetros";
	vel = v; numArrows = n; strung = s;
	game->addEventListener(this);
}
Bow::~Bow()
{
	game->removeEventListener(this);
}
void Bow::handleEvent(const SDL_Event& event)
{
	// Si se ha presionado una tecla
	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		switch (event.key.key)
		{
		// Movimiento
		case SDLK_DOWN: dirY = 1; break;
		case SDLK_UP: dirY = -1; break;
		// Armar el arco
		case SDLK_LEFT: 
			if (numArrows>0) strung = true; 
			break;
		// Disparar el arco
		case SDLK_RIGHT:
			if (strung && numArrows > 0) Shoot();
			break;
		default: break;
		}
	}
	// Si se ha soltado una tecla
	else if (event.type == SDL_EVENT_KEY_UP)
	{
		if (event.key.key == SDLK_DOWN && dirY == 1) dirY = 0;
		else if (event.key.key == SDLK_UP && dirY == -1) dirY = 0;
	}
}
bool Bow::update(float delta)
{
	// Movimiento segun el input
	body.move(Vector2D<float>(0.0, dirY * delta * vel));
	// Clamp del movimiento a los bordes de la pantalla
	// Clamp superior
	if (body.getTopLeftCorner().getY() < 0)
	body = Rectangle(Point2D<float>(body.getTopLeftCorner().getX(), 0), body.getWidth(), body.getHeight());
	// Clamp inferior
	else if (body.getTopLeftCorner().getY()+body.getHeight() > SDLApplication::WINDOW_HEIGHT)
	body = Rectangle(Point2D<float>(body.getTopLeftCorner().getX(), SDLApplication::WINDOW_HEIGHT - body.getHeight()), body.getWidth(), body.getHeight());
	// No se destruye en ningun caso durante el juego
	return true;
}
void Bow::render() const
{
	if (texture)
	{
		// Los parametros extra y el operador para las diferentes texturas
		texture->renderFrame(body.to_sdl(),0,strung ? 0 : 1);
	}
}
void Bow::Shoot()
{
	if (game)
	{
		// TopleftCorner - parte width del arco para que salga desde el medio 
		getState()->addSceneObject(
			new Arrow(getState(), Rectangle{Point2D<float>{body.getTopLeftCorner() + Point2D<float>(0,body.getHeight() / 2)},PlayState::ARROW_WIDTH,PlayState::ARROW_HEIGHT})
		);
		// Desarma el arco
		strung = false;
		// Quita una flecha del total y la añade al playstate
		getState()->addArrows(1);
		--numArrows;
	}
}
void Bow::addArrows(int n) {
	numArrows += n;
}
void Bow::Save(std::ostream& out) const
{
	out << "Bow ";
	SceneObject::Save(out);
	out << vel << " " << numArrows << " " << strung << " ";
}