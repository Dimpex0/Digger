//
// Created by dimitar on 20.12.26
//

#include "Game.h"

#include <ctime>

#include "constants.h"

Game::~Game() noexcept {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Game::init() {
    if (window) {
        return true;
    }
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        return false;
    }

    window = SDL_CreateWindow(
        "Digger",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_HIDDEN | SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!window) {
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_DestroyWindow(window);
        window = nullptr;
        return false;
    }

    SDL_DisplayMode displayMode;
    if (SDL_GetDesktopDisplayMode(
        SDL_GetWindowDisplayIndex(window), &displayMode) != 0) {
        return false;
    }

    levelConfig.gridWidth = displayMode.w / TILE_SIZE;
    levelConfig.gridHeight = displayMode.h / TILE_SIZE;
    level.init(levelConfig);
    SDL_ShowWindow(window);

    return true;
}

void Game::run() {
    running = true;

    Uint64 previousTime = SDL_GetPerformanceCounter();
    const Uint64 frequency = SDL_GetPerformanceFrequency();

    while (running) {
        Uint64 currentTime = SDL_GetPerformanceCounter();

        double deltaTime = static_cast<double>(currentTime - previousTime) / frequency;
        previousTime = currentTime;
        handleEvents();

        if (!running) {
            break;
        }

        update(deltaTime);
        render();
        SDL_Delay(32);
    }
}

Direction Game::getDirection() const {
    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    if (keys[SDL_SCANCODE_UP]) return Direction::UP;
    if (keys[SDL_SCANCODE_DOWN]) return Direction::DOWN;
    if (keys[SDL_SCANCODE_LEFT]) return Direction::LEFT;
    if (keys[SDL_SCANCODE_RIGHT]) return Direction::RIGHT;

    return Direction::NONE;
}

void Game::handleEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
                break;
            default:
                break;
        }
    }

    level.setPlayerDirection(getDirection());
}

void Game::render() const {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    level.render(renderer);
    SDL_RenderPresent(renderer);
}

void Game::update(double deltaTime) {
    level.update(deltaTime);
}
