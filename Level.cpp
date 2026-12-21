//
// Created by dimitar on 20.12.26
//

#include "Level.h"

void Level::render(SDL_Renderer *renderer) const {
    map.render(renderer);
    player.render(renderer);
}

void Level::init(const LevelConfig& config) {
    this->config = config;
    map.init(config.gridHeight, config.gridWidth);
    const Position& playerPosition = player.init(config.gridHeight, config.gridWidth);
    map.initTunnels(playerPosition, {20, 5});
}

void Level::update(double deltaTime) {

}
