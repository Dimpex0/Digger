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
    void init(int rows, int columns);
    void initTunnels(const Position& player, const std::vector<Position>& enemies);
    void render(SDL_Renderer* renderer) const;

    void dig(int row, int col);

    bool isInside(int row, int col) const;
    bool isTunnel(int row, int col) const;

private:

private:
    std::vector<std::vector<Tile>> tiles;
};


#endif //DIGGER_MAP_H