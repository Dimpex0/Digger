//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_LEVEL_H
#define DIGGER_LEVEL_H

#include <SDL2/SDL.h>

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
    void movePlayer(Direction direction);

private:

private:
    LevelConfig config;

    Map map;

    Player player;
    Position playerStartPosition;
    Direction playerDirection = Direction::NONE;
};


#endif //DIGGER_LEVEL_H