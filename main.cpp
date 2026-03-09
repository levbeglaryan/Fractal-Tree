#include <SDL2/SDL.h>
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <ctime>

float width = 800.f, height = 800.f;

void branch(SDL_Renderer* renderer, int x, int y, float alpha, float beta, float scale, float l) {
	if (l <= 0.1f) return;

	int x2 = l * sin(alpha) + x;
	int y2 = -l * cos(alpha) + y;
	if (l < 10) SDL_SetRenderDrawColor(renderer, std::rand() % 256, std::rand() % 256, std::rand() % 256, 0);
	SDL_RenderDrawLine(renderer, x, y, x2, y2);
	if (l < 10) SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);

	branch(renderer, x2, y2, alpha - beta * M_PI / 180.f, beta, scale, l * scale);
	branch(renderer, x2, y2, alpha + beta * M_PI / 180.f, beta, scale, l * scale);
}

int main() {
	std::srand(std::time(nullptr));

	SDL_Init(SDL_INIT_VIDEO);
	SDL_Window* window = SDL_CreateWindow("Fractal tree", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	float alpha = 1, max_alpha = 50, step = 1.f;
	float l = (width + height) / 11.f, r = 0.65f;
	unsigned int fps = 20;

	for (int i = 0; i < max_alpha; ++i, alpha += step) {
		// Clear and draw the root
		SDL_SetRenderDrawColor(renderer, std::rand() % 256, std::rand() % 256, std::rand() % 256, 0);
		SDL_RenderClear(renderer);
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
		SDL_RenderDrawLine(renderer, width / 2.f, height, width / 2.f, height * 4.f / 5.f);

		// Draw branches
		branch(renderer, width / 2.f, height * 4.f / 5.f, M_PI / 180.f, alpha, r, l);
		
		SDL_RenderPresent(renderer);
		SDL_Delay(fps);
	}

	SDL_Delay(3000);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}