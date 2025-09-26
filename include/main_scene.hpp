#ifndef MAIN_SCENE_HPP
#define MAIN_SCENE_HPP


#include <string>
#include "raylib.h"
#include "scene.hpp"


class MainScene final : public Scene{
    public:
        MainScene(const std::string &name);
        ~MainScene() = default;

        void Update() override final;
        void Draw() const override final;
};


#endif