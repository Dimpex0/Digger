//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_GAME_H
#define DIGGER_GAME_H

#include <SDL2/SDL.h>

#include "Direction.h"
#include "Level.h"

class Game {
public:
    ~Game() noexcept;

    bool init();
    void run();

    [[nodiscard]] Direction getDirection() const;

private:
    void handleEvents();
    void render() const;
    void update(double deltaTime);

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = false;

    short levelNumber = 1;
    LevelConfig levelConfig;
    Level level;
};


#endif //DIGGER_GAME_H