//
// Created by dimitar on 12/21/26.
//

#include "Enemy.h"

#include "constants.h"

Enemy::Enemy(const Position &position)
    : position(position)
{}

void Enemy::render(SDL_Renderer *renderer) const {
    SDL_SetRenderDrawColor(renderer, 171, 19, 9, 255);
    SDL_Rect rect = {position.x * TILE_SIZE, position.y * TILE_SIZE, TILE_SIZE, TILE_SIZE};
    SDL_RenderFillRect(renderer, &rect);
}

void Enemy::move(Direction direction) {
    Position next = position;

    switch (direction) {
        case Direction::UP:
            next.y--;
            break;
        case Direction::DOWN:
            next.y++;
            break;
        case Direction::LEFT:
            next.x--;
            break;
        case Direction::RIGHT:
            next.x++;
            break;
        case Direction::NONE:
            break;
    }

    position = next;
}
