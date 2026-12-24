//
// Created by dimitar on 20.12.26
//

#include "Level.h"

#include <iostream>
#include <queue>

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
    static int TIMER = 1;
    if (TIMER >= deltaTime) {
        TIMER -= deltaTime;
        return;
    }
    TIMER = 1;
    std::cout << deltaTime << '\n';
    struct Step {
        Position position;
        int prevPosition;
        Direction startDirection;
    };

    for (Enemy& enemy : enemies) {
        std::vector<std::vector<bool>> visited(map.getRows(), std::vector<bool>(map.getColumns(), false));

        std::vector<Step> path;
        std::queue<int> q;
        q.push(0);
        path.emplace_back(enemy.getPosition(), -1, Direction::NONE);
        while (!q.empty()) {
            int stepIndex = q.front();
            Step currStep = path[stepIndex];
            Position currPosition = currStep.position;
            Direction currDirection = currStep.startDirection;
            q.pop();

            if (currPosition == player.getPosition()) {
                enemy.move(currDirection);
                break;
            }

            Position nextPositions[4] = {
                {currPosition.x + 1, currPosition.y},
                {currPosition.x, currPosition.y + 1},
                {currPosition.x - 1, currPosition.y},
                {currPosition.x, currPosition.y - 1},
            };

            Direction directions[4] = {
                Direction::RIGHT,
                Direction::DOWN,
                Direction::LEFT,
                Direction::UP
            };

            for (int i = 0; i < 4; i++) {
                const Position& nextPosition = nextPositions[i];

                if (map.isTunnel(nextPosition) &&
                    !visited[nextPosition.y][nextPosition.x]) {

                    Direction nextDirection = currDirection;

                    if (nextDirection == Direction::NONE) {
                        nextDirection = directions[i];
                    }

                    path.push_back({
                        nextPosition,
                        stepIndex,
                        nextDirection
                    });

                    visited[nextPosition.y][nextPosition.x] = true;
                    q.push(static_cast<int>(path.size()) - 1);
                    }
            }
        }
    }

}

void Level::spawnEnemies(double deltaTime) {
    static double TIMER = config.enemiesSpawnDelay;

    if (TIMER >= deltaTime) {
        TIMER -= deltaTime;
        return;
    }

    TIMER = config.enemiesSpawnDelay;

    if (enemies.size() < config.enemiesCount) {
        enemies.emplace_back(enemyStartPosition);
    }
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
