#ifndef TILE_HPP
#define TILE_HPP


#include <string>
#include "raylib.h"
#include "game_object.hpp"
#include "tile_map.hpp"


class Tile final : public GameObject{
    private:
        bool debug = false;
        TileMap &tileMap = TileMap::GetInstance();
        std::string textureName = "";

    public:
        Tile(const std::string &textureName);

        void Update() override final;
        void Draw() const override final;
};


#endif