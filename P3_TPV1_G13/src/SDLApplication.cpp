#include "SDLApplication.h"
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
	TextureSpec{"butterfly.png", 4, 10}
};

SDLApplication::SDLApplication()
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
	font = TTF_OpenFont("../assets/font/font.ttf", 24);
	if (!font) throw FileNotFoundError("../assets/font/font.ttf");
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