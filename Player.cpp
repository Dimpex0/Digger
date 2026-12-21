//
// Created by dimitar on 12/21/26.
//

#include "Player.h"

#include "constants.h"

const Position & Player::init(int rows, int cols) {
    const int x = static_cast<int>(cols * 0.20);
    const int y = static_cast<int>(rows * 0.80);
    position = Position(x, y);
    return position;
}

void Player::render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, 235, 235, 35, 255);
    SDL_Rect rect = {position.x * TILE_SIZE + TILE_SIZE_DIFF / 2,
        position.y * TILE_SIZE + TILE_SIZE_DIFF / 2,
        TILE_SIZE - TILE_SIZE_DIFF,
        TILE_SIZE - TILE_SIZE_DIFF};
    SDL_RenderFillRect(renderer, &rect);
}
