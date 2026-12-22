//
// Created by dimitar on 12/21/26.
//

#include "Enemy.h"

#include "constants.h"

Enemy::Enemy(const Position &position) {
    this->position = position;
}

void Enemy::render(SDL_Renderer *renderer) const {
    SDL_SetRenderDrawColor(renderer, 171, 19, 9, 255);
    SDL_Rect rect = {position.x * TILE_SIZE, position.y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
    SDL_RenderDrawRect(renderer, &rect);
}
