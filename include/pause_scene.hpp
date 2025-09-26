#ifndef PAUSE_SCENE_HPP
#define PAUSE_SCENE_HPP


#include <string>
#include "raylib.h"
#include "scene.hpp"


class PauseScene final : public Scene{
    public:
        PauseScene(const std::string &name);

        void Update() override final;
        void Draw() const override final;
};


#endif