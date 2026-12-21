//
// Created by dimitar on 20.12.26
//

#include "Level.h"

void Level::render(SDL_Renderer *renderer) const {
    map.render(renderer);
}

void Level::init(const LevelConfig& config) {
    this->config = config;
    map.init(config.gridHeight, config.gridWidth);
}

void Level::update(double deltaTime) {

}
