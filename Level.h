//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_LEVEL_H
#define DIGGER_LEVEL_H

#include <SDL2/SDL.h>

#include "Map.h"

#include "LevelConfig.h"


class Level {
public:
    void generate(const LevelConfig& config, int width, int height);
    void update(double deltaTime);
    void render(SDL_Renderer* renderer) const;

    bool isCompleted() const;
    void restartAfterDeath();

private:

private:
    LevelConfig config;
    Map map;
};


#endif //DIGGER_LEVEL_H