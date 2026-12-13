#include "SDLApplication.h"
#include "GameState.h"
#include "../libs/misc/include/checkML.h"
// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, SDLApplication::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"arrow.png"},
	TextureSpec{"balloons.png", 7, 6},
	TextureSpec{"butterfly.png", 4, 10},
	TextureSpec{"rewards.png",10,8},
	{"menuBackground.png"}
};

SDLApplication::SDLApplication() : startTime(0)
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError("SDL_Init: ");

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
		WINDOW_WIDTH, WINDOW_HEIGHT,
		0, &window, &renderer)
		|| !SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, 1))
		throw SDLError("Window or renderer: ");
	// Texto y motor de texto
	if (!TTF_Init()) throw SDLError("Text: ");
	font = TTF_OpenFont("../assets/fonts/Macondo-Regular.ttf", 24);
	if (!font) throw FileNotFoundError("../assets/fonts/Macondo-Regular.ttf");
	engine = TTF_CreateRendererTextEngine(renderer);
	if (!engine) throw SDLError("Engine: ");

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
	}
	catch (...) {
		// liberar la memoria reservada
		TTF_CloseFont(font);
		TTF_DestroyRendererTextEngine(engine);
		TTF_Quit();
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		for (auto& texture : textures) {
			delete texture;
		}
		throw; // relanza la excepción
	}
}
SDLApplication::~SDLApplication()
{
	// Gamestates, los popea y al ser sharedpointers se borran solitos (o deberian)
	while (!empty()) popState(); 
	// Texturas
	for (auto& texture : textures) {
		delete texture;
	}
	// Cosas SDL
	TTF_CloseFont(font); // Quita la fuente
	TTF_DestroyRendererTextEngine(engine); // Quita el motor
	TTF_Quit(); // Quita TTF
	SDL_DestroyRenderer(renderer); // Destruye el renderer
	SDL_DestroyWindow(window); // Destruye la ventana
}
void SDLApplication::run()
{
	// El juego comienza con el menu principal
	pushState(new MainMenuState(this));
	// bucle principal
	while (!exit && !empty()) {
		startTime = SDL_GetTicks();
		// Manejo de eventos, el quit se maneja desde fuera
		SDL_Event event;
		if (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) { exit = true; break; }
			else handleEvent(event);
		}
		// Update con el tiempo por frame que se busca
		update(FRAME_PERIOD);
		// Render
		SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, 255);
		SDL_RenderClear(renderer);
		render();
		SDL_RenderPresent(renderer);
		// Se calcula el tiempo del frame desde el start y si se ha llegado al frame period que queriamos
		frameTime = SDL_GetTicks() - startTime;
		if (frameTime < FRAME_PERIOD) {
			// Si no hace delay por lo que quede para el frame period
			SDL_Delay(FRAME_PERIOD - frameTime);
		}
	}
}
void SDLApplication::setBackgroundColor(SDL_Color color)
{
	bgColor = color;
	if (!SDL_SetRenderDrawColor(renderer, bgColor.r, bgColor.g, bgColor.b, 1))
		throw SDLError("Renderer");
}