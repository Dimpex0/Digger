//
// Created by dimitar on 12/21/26.
//

#ifndef DIGGER_ENEMY_H
#define DIGGER_ENEMY_H

#include <SDL2/SDL.h>

#include "Direction.h"
#include "Position.h"


class Enemy {
public:
    Enemy() = default;
    Enemy(const Position& position);

    void render(SDL_Renderer* renderer) const;

    void setPosition(const Position& pos) {position = pos;}
    [[nodiscard]] const Position& getPosition() const {return position;}
    void move(Direction direction);

private:

private:
    Position position;
};


#endif //DIGGER_ENEMY_H