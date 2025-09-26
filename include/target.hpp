#ifndef TARGET_HPP
#define TARGET_HPP


#include "raylib.h"
#include "game_object.hpp"
#include "scene.hpp"
#include "tile_map.hpp"


class Target final : public GameObject{
    private:
        bool debug = false;

    public:
        Target();

        void Update() override final;
        void Draw() const override final;
        void OnCollision(const GameObject &other) override final;
};


#endif