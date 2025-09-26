#ifndef TILE_MAP_HPP
#define TILE_MAP_HPP


#include <cstddef>
#include <vector>
#include <string>
#include "raylib.h"
#include "resource_manager.hpp"


class TileMap{
    private:
        TileMap();
        ~TileMap() = default;

    public:
        TileMap(const TileMap &) = delete;
        TileMap &operator =(const TileMap &) = delete;

        static TileMap &GetInstance();

        void DrawTile(const std::string &name, const Vector2 &position);
        void DrawTile(const std::string &name, const Vector2 &position, bool flipX);
};


#endif