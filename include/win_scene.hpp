#ifndef WIN_SCENE_HPP
#define WIN_SCENE_HPP


#include <string>
#include "scene.hpp"


class WinScene final : public Scene{
    public:
        WinScene(const std::string &name);

        void Update() override final;
        void Draw() const override final;
};


#endif