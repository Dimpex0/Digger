//
// Created by dimitar on 20.12.26
//

#include "Level.h"

void Level::render(SDL_Renderer *renderer) const {
    map.render(renderer);
    player.render(renderer);
}

void Level::movePlayer(Direction direction) {
    if (direction == Direction::NONE) return;

    Position nextPosition = player.getNextPosition(direction);

    if (!map.isInside(nextPosition)) return;

    map.dig(nextPosition);
    player.move(nextPosition);
    playerDirection = Direction::NONE;
}

void Level::init(const LevelConfig& config) {
    this->config = config;
    map.init(config.gridHeight, config.gridWidth);
    const Position& playerPosition = player.init(config.gridHeight, config.gridWidth);
    playerStartPosition = playerPosition;
    map.initTunnels(playerPosition, {20, 5});
}

void Level::update(double deltaTime) {
    movePlayer(playerDirection);
}
