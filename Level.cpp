//
// Created by dimitar on 20.12.26
//

#include "Level.h"
#include "constants.h"

void Level::render(SDL_Renderer *renderer) const {
    map.render(renderer);
}

void Level::generate(const LevelConfig& config, int width, int height) {
    this->config = config;
    map.generate(height / TILE_SIZE, width / TILE_SIZE);
}

void Level::update(double deltaTime) {

}
