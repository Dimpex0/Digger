//
// Created by dimitar on 20.12.26
//

#include "Map.h"
#include "constants.h"

void Map::init(int rows, int columns) {
    tiles.assign(
        rows,
        std::vector<Tile>(columns, Tile::DIRT));
}

void Map::initTunnels(const Position &player, const std::vector<Position> &enemies) {
    
}

void Map::render(SDL_Renderer *renderer) const {
    for (int row = 0; row < tiles.size(); row++) {
        for (int col = 0; col < tiles[row].size(); col++) {
            SDL_Rect rect = {.x = col * TILE_SIZE, .y = row * TILE_SIZE, .w = TILE_SIZE, .h = TILE_SIZE};

            switch (tiles[row][col]) {
                case Tile::DIRT:
                    SDL_SetRenderDrawColor(renderer, 137, 88, 50, 255);
                    break;
                case Tile::TUNNEL:
                    SDL_SetRenderDrawColor(renderer, 25, 25, 25, 255);
                    break;
                default:
                    break;
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }
}

void Map::dig(int row, int col) {
    if (row >= 0 && row < tiles.size() && col >= 0 && col < tiles[row].size()) {
        tiles[row][col] = Tile::TUNNEL;
    }
}

bool Map::isInside(int row, int col) const {
    return row >= 0 && row < static_cast<int>(tiles.size()) && col >= 0 && col < static_cast<int>(tiles[row].size());
}

bool Map::isTunnel(int row, int col) const {
    return isInside(row, col) && tiles[row][col] == Tile::TUNNEL;
}
