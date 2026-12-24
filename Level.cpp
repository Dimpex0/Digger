//
// Created by dimitar on 20.12.26
//

#include "Level.h"

#include <iostream>
#include <queue>

#include "constants.h"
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

void Level::moveEnemies(double deltaTime) {
    static double TIMER = ENEMY_MOVE_INTERVAL;
    if (TIMER >= deltaTime) {
        TIMER -= deltaTime;
        return;
    }
    TIMER = ENEMY_MOVE_INTERVAL;

    for (Enemy& enemy : enemies) {
        Direction direction = findEnemyDirection(enemy.getPosition(), false);

        if (direction == Direction::NONE) {
            direction = findEnemyDirection(enemy.getPosition(), true);
        }

        enemy.move(direction);
    }
}

Direction Level::findEnemyDirection(const Position &start, bool allowOccupiedPath) const {
    struct Step {
        Position position;
        Direction startDirection;
    };

    std::vector<std::vector<bool>> visited(
        map.getRows(), std::vector<bool>(map.getColumns(), false));

    std::queue<Step> q;
    q.emplace(start, Direction::NONE);
    visited[start.y][start.x] = true;

    while (!q.empty()) {
        const Step curr = q.front();
        q.pop();

        if (curr.position == player.getPosition()) {
            return curr.startDirection;
        }

        const Position nextPositions[] {
            {curr.position.x + 1, curr.position.y},
            {curr.position.x, curr.position.y + 1},
            {curr.position.x - 1, curr.position.y},
            {curr.position.x, curr.position.y - 1}
        };

        constexpr Direction directions[] = {
            Direction::RIGHT,
            Direction::DOWN,
            Direction::LEFT,
            Direction::UP
        };

        for (int i = 0; i < 4; i++) {
            const Position& next = nextPositions[i];

            if (!map.isTunnel(next) || visited[next.y][next.x]) continue;

            const bool isFirstStep = curr.startDirection == Direction::NONE;

            if (isEnemyAt(next) && (!allowOccupiedPath || isFirstStep)) continue;

            Direction direction = isFirstStep ? directions[i] : curr.startDirection;

            visited[next.y][next.x] = true;
            q.emplace(next, direction);
        }
    }

    return Direction::NONE;
}

void Level::spawnEnemies(double deltaTime) {
    static double TIMER = config.enemiesSpawnDelay;

    if (TIMER >= deltaTime) {
        TIMER -= deltaTime;
        return;
    }

    if (enemies.size() < config.enemiesCount && !isEnemyAt(enemyStartPosition)) {
        enemies.emplace_back(enemyStartPosition);
        TIMER = config.enemiesSpawnDelay;
    }
}

bool Level::isEnemyAt(const Position &position) const {
    for (const Enemy& enemy : enemies) {
        if (enemy.getPosition() == position) {
            return true;
        }
    }

    return false;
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
    moveEnemies(deltaTime);
    spawnEnemies(deltaTime);
}
