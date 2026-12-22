//
// Created by dimitar on 20.12.26
//

#include "Level.h"

#include "Utils.h"

void Level::render(SDL_Renderer *renderer) const {
    map.render(renderer);
    player.render(renderer);
    for (const Enemy& enemy : enemies) {
        enemy.render(renderer);
    }
}

Position Level::generateStartPositionPlayer() const {
    const int x = Utils::getRandom(0, static_cast<int>(config.gridWidth * 0.20));
    const int y = Utils::getRandom(static_cast<int>(config.gridHeight * 0.80), config.gridHeight - 1);
    return Position{x, y};
}

void Level::movePlayer(Direction direction) {
    if (direction == Direction::NONE) return;

    Position nextPosition = player.getNextPosition(direction);

    if (!map.isInside(nextPosition)) return;

    map.dig(nextPosition);
    player.move(nextPosition);
    playerDirection = Direction::NONE;
}

Position Level::generateStartPositionEnemy() const {
    const int x = Utils::getRandom(static_cast<int>(config.gridWidth * 0.80), config.gridWidth - 1);
    const int y = Utils::getRandom(0, static_cast<int>(config.gridHeight * 0.20));
    return Position{x, y};
}

void Level::init(const LevelConfig &config) {
    this->config = config;

    map = Map(config.gridHeight, config.gridWidth);

    playerStartPosition = generateStartPositionPlayer();
    enemyStartPosition = generateStartPositionEnemy();

    player.setPosition(playerStartPosition);

    enemies.clear();
    enemies.emplace_back(enemyStartPosition);

    map.initTunnels(playerStartPosition, enemyStartPosition);
}

void Level::update(double deltaTime) {
    movePlayer(playerDirection);
}
