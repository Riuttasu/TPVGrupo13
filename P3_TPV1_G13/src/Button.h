#ifndef BUTTON_H
#define BUTTON_H

// Includes
#include <functional>
#include <vector>
#include "Label.h"
#include "EventHandler.h"
#include "rectangle.h"
// Alias
using Callback = std::function<void()>;
// Clase principal
class Button : public Label, public EventHandler
{
private:
	std::vector<Callback> funcs;
	SDL_FRect boundingBox;
	bool hover;
	void emit();
public:
	// Construccion y destruccion
	Button(GameState* g, Rectangle pos, std::string txt,Callback func);
	~Button();
	// Otros metodos
	void connect(Callback func); // Anadir otra funcion al boton
	// Overrides
	bool update(float delta) override;
	void render() const override;
	void handleEvent(const SDL_Event& event) override;

};
#endif // !BUTTON_H