//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_MAP_H
#define DIGGER_MAP_H

#include <SDL2/SDL.h>

#include <vector>

#include "Position.h"

enum class Tile {
    DIRT,
    TUNNEL,
};

class Map {
public:
    Map() = default;
    Map(int rows, int columns);
    void initTunnels(const Position& player, const Position& enemy);
    void render(SDL_Renderer* renderer) const;

    void dig(const Position& position);

    [[nodiscard]] bool isInside(const Position& position) const;
    [[nodiscard]] bool isTunnel(const Position& position) const;

    [[nodiscard]] int getRows() const {return static_cast<int>(tiles.size()); }
    [[nodiscard]] int getColumns() const {return tiles.empty() ? 0 : static_cast<int>(tiles[0].size());}
    [[nodiscard]] const std::vector<std::vector<Tile>>& getTiles() const { return tiles; }

private:

private:
    std::vector<std::vector<Tile>> tiles;
};


#endif //DIGGER_MAP_H