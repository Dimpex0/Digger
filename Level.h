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
    [[nodiscard]] Position generateStartPositionPlayer() const;
    void setPlayerDirection(Direction direction) {playerDirection = direction;}
    void movePlayer(Direction direction);

    // Enemy actions
    [[nodiscard]] Position generateStartPositionEnemy() const;


private:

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