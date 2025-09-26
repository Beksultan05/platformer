#ifndef CHARACTER_HPP
#define CHARACTER_HPP


// #include <cstddef>
#include <map>
#include <string>
#include <vector>
// #include "raylib.h"
// #include "raymath.h"
#include "game_object.hpp"
#include "tile_map.hpp"


class Character : public GameObject{
    private:
        bool debug = false, flipX = false, useGravity = true;
        float animationTimer = 0.0f, frameDuration = 0.18f;
        TileMap &tileMap = TileMap::GetInstance();
        std::size_t frame_index = 0;
        std::string currentAnimation = "";
        std::map<std::string, std::vector<std::string>> animations;

    public:
        bool GetFlipX() const;
        void SetFlipX(bool flipX);

        void SetGravity(bool useGravity);

        void AddAnimation(const std::string &name, const std::vector<std::string> &frames);
        void SetAnimation(const std::string &name);

        void Update() override;
        void Draw() const override final;
};


#endif