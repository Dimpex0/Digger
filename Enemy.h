//
// Created by dimitar on 12/21/26.
//

#ifndef DIGGER_ENEMY_H
#define DIGGER_ENEMY_H

#include "Position.h"


class Enemy {
public:
    void setPosition(const Position& pos) {position = pos;}
    const Position& getPosition() const {return position;}

private:

private:
    Position position;
};


#endif //DIGGER_ENEMY_H