#ifndef GAME_HPP
#define GAME_HPP


#include <memory>
#include <string>
#include "raylib.h"
#include "scene.hpp"


class Game{
    private:
        SceneManager &sceneManager = SceneManager::GetInstance();

    public:
        Game(int width, int height, const std::string &title);
        ~Game();

        void Run();
};


#endif