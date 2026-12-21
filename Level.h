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

    bool isCompleted() const;
    void restartAfterDeath();

private:

private:
    LevelConfig config;
    Map map;
    Player player;
};


#endif //DIGGER_LEVEL_H