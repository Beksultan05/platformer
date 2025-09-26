#ifndef BULLET_HPP
#define BULLET_HPP


#include "raylib.h"
#include "game_object.hpp"
#include "tile_map.hpp"


class Bullet final : public GameObject{
    private:
        static bool debug;
        bool flipX = false;
        float speedX = 8.0f;

    public:
        Bullet(bool flipX);

        void Update() override final;
        void Draw() const override final;
        void OnCollision(const GameObject &other) override final;
};


#endif