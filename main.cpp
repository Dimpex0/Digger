#include "Game.h"

int main() {
    Game game;
    if (!game.init()) {
        return 1;
    }

    SDL_Delay(5000);
    return 0;
}