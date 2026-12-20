//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_GAME_H
#define DIGGER_GAME_H

#include <SDL2/SDL.h>

class Game {
public:
    ~Game() noexcept;

    bool init();
    void run();

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
};


#endif //DIGGER_GAME_H