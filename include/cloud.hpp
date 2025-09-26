#ifndef CLOUD_HPP
#define CLOUD_HPP


#include <cstdlib>
#include <string>
#include "raylib.h"
#include "game_object.hpp"
#include "tile_map.hpp"


class Cloud final : public GameObject{
    private:
        TileMap &tileMap = TileMap::GetInstance();
        std::string name = "";

    public:
        Cloud();

        void Update() override final;
        void Draw() const override final;
};


#endif