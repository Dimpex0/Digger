//
// Created by dimitar on 20.12.26
//

#include <queue>

#include "Map.h"
#include "constants.h"

void Map::init(int rows, int columns) {
    tiles.assign(
        rows,
        std::vector<Tile>(columns, Tile::DIRT));
}

void Map::initTunnels(const Position& player, const Position& enemy) {
    if (!isInside(player) || !isInside(enemy))
        return;

    struct Step {
        Position position;
        int prev;
    };

    std::vector<Step> path;
    std::queue<int> q;

    std::vector<std::vector<bool>> visited(
        getRows(),
        std::vector<bool>(getColumns(), false)
    );

    path.push_back({player, -1});
    q.push(0);

    visited[player.y][player.x] = true;

    int targetIndex = -1;

    while (!q.empty()) {
        int currIndex = q.front();
        q.pop();

        Position currPosition = path[currIndex].position;

        if (currPosition == enemy) {
            targetIndex = currIndex;
            break;
        }

        Position nextPositions[] = {
            {currPosition.x + 1, currPosition.y},
            {currPosition.x, currPosition.y + 1},
            {currPosition.x - 1, currPosition.y},
            {currPosition.x, currPosition.y - 1}
        };

        for (const Position& next : nextPositions) {
            if (isInside(next) && !visited[next.y][next.x]) {
                visited[next.y][next.x] = true;

                path.push_back({next, currIndex});
                q.push(static_cast<int>(path.size()) - 1);
            }
        }
    }

    while (targetIndex != -1) {
        dig(path[targetIndex].position);
        targetIndex = path[targetIndex].prev;
    }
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

void Map::dig(const Position& position) {
    if (position.y >= 0 && position.y < tiles.size() && position.x >= 0 && position.x < tiles[position.y].size()) {
        tiles[position.y][position.x] = Tile::TUNNEL;
    }
}

bool Map::isInside(const Position& position) const {
    return position.y >= 0 && position.y < static_cast<int>(tiles.size()) &&
        position.x >= 0 && position.x < static_cast<int>(tiles[position.y].size());
}

bool Map::isTunnel(const Position& position) const {
    return isInside(position) && tiles[position.y][position.x] == Tile::TUNNEL;
}
