//
// Created by dimitar on 20.12.26
//

#ifndef DIGGER_LEVELCONFIG_H
#define DIGGER_LEVELCONFIG_H

struct LevelConfig {
    int gridWidth;
    int gridHeight;
    int enemiesCount = 2;
    int enemiesSpawnDelay = 5;
};

#endif //DIGGER_LEVELCONFIG_H