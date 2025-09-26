#ifndef LOSE_SCENE_HPP
#define LOSE_SCENE_HPP


#include <string>
#include "raylib.h"
#include "scene.hpp"


class LoseScene final : public Scene{
    public:
        LoseScene(const std::string &name);

        void Update() override final;
        void Draw() const override final;
};


#endif