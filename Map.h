//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_MAP_H
#define DIGGER_MAP_H

#include <SDL2/SDL.h>

#include <vector>

enum class Tile {
    DIRT,
    TUNNEL,
};

class Map {
public:
    void generate(int rows, int columns);
    void render(SDL_Renderer* renderer) const;

    void dig(int row, int col);

    bool isInside(int row, int col) const;
    bool isTunnel(int row, int col) const;

private:

private:
    std::vector<std::vector<Tile>> tiles;
};


#endif //DIGGER_MAP_H