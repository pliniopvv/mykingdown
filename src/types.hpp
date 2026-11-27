#ifndef __TYPES_HPP__
#define __TYPES_HPP__
#include <unordered_map>

typedef struct {
    char code;
    bool through;
} TileMap;

typedef std::unordered_map<int, Texture2D> TextMap;
typedef std::vector<TileMap> Cell;
typedef std::vector<Cell> Map;

#endif