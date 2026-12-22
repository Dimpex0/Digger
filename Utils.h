//
// Created by dimitar on 22.12.26
//

#ifndef DIGGER_UTILS_H
#define DIGGER_UTILS_H

#include <random>


class Utils {
public:
    static int getRandom(int min, int max);
};

// https://en.cppreference.com/cpp/numeric/random/uniform_int_distribution
inline int Utils::getRandom(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<> distrib(min, max);

    return distrib(gen);
}

#endif //DIGGER_UTILS_H
