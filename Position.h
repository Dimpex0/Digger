//
// Created by dimitar on 21.12.26
//

#ifndef DIGGER_POSITION_H
#define DIGGER_POSITION_H

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

#endif //DIGGER_POSITION_H