#include "Game.h"
#include <iostream>

int main() {
    Game game;
    if (!game.init()) {
        std::cerr << SDL_GetError() << std::endl;
        return 1;
    }

    game.run();

    return 0;
}