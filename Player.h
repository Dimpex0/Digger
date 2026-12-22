//
// Created by dimitar on 12/21/26.
//

#ifndef DIGGER_PLAYER_H
#define DIGGER_PLAYER_H

#include <SDL_render.h>

#include "Direction.h"
#include "Position.h"


class Player {
public:
    Player() = default;
    Player(const Position& position);
    void render(SDL_Renderer* renderer) const;

    void setPosition(const Position& pos) {position = pos;}
    [[nodiscard]] const Position& getPosition() const {return position;}
    [[nodiscard]] Position getNextPosition(Direction direction) const;
    void move(const Position& next);

private:

private:
    Position position;
    static constexpr int TILE_SIZE_DIFF = 8;
};


#endif //DIGGER_PLAYER_H