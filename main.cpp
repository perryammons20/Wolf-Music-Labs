#include "AudioEngine.h"
#include <SDL3/SDL.h>

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        SDL_Log("SDL initialization failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Wolf Music Labs", 1100, 720, SDL_WINDOW_RESIZABLE);

    if (window == nullptr) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    wml::AudioEngine audio;
    const bool audioReady = audio.start();

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT ||
                (event.type == SDL_EVENT_KEY_DOWN &&
                 event.key.key == SDLK_ESCAPE)) {
                running = false;
            }
        }

        SDL_SetWindowTitle(
            window,
            audioReady
                ? "Wolf Music Labs - Audio engine ready (ESC to quit)"
                : "Wolf Music Labs - Audio device unavailable (ESC to quit)");
        SDL_Delay(16);
    }

    audio.stop();
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
cd Wolf-Music-Labs

git init
git add .
git commit -m "Initial Wolf Music Labs DAW foundation"

git remote add origin https://github.com/perryammons20/Wolf-Music-Labs.git
git branch -M main
git push -u origin main
