//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_LEVEL_H
#define DIGGER_LEVEL_H

#include "Enemy.h"
#include "Map.h"

#include "LevelConfig.h"
#include "Player.h"


class Level {
public:
    void init(const LevelConfig& config);
    void update(double deltaTime);
    void render(SDL_Renderer* renderer) const;

    [[nodiscard]] bool isCompleted() const;
    void restartAfterDeath();

    // Player actions
    void setPlayerDirection(Direction direction) {playerDirection = direction;}

private:
    // Player actions
    [[nodiscard]] Position generateStartPositionPlayer() const;
    void movePlayer(Direction direction);

    // Enemy actions
    [[nodiscard]] Position generateStartPositionEnemy() const;
    void moveEnemies(double deltaTime);
    [[nodiscard]] Direction findEnemyDirection(const Position& start, bool allowOccupiedPath) const;
    void spawnEnemies(double deltaTime);
    [[nodiscard]] bool isEnemyAt(const Position& position) const;

private:
    LevelConfig config;

    Map map;

    // Player
    Player player;
    Position playerStartPosition;
    Direction playerDirection = Direction::NONE;

    // Enemy
    Position enemyStartPosition;
    std::vector<Enemy> enemies;
};


#endif //DIGGER_LEVEL_H