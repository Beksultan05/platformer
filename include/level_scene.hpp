#ifndef LEVEL_SCENE_HPP
#define LEVEL_SCENE_HPP


#include <algorithm>
#include <cstddef>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <fstream>
#include "scene.hpp"
#include "game_object.hpp"


class LevelScene final : public Scene{
    private:
        std::vector<std::string> lines;

    public:
        std::vector<std::unique_ptr<GameObject>> gameObjects;

        LevelScene(const std::string &name);

        void AddGameObject(std::unique_ptr<GameObject> gameObject);
        void LoadLevel(std::size_t n);
        void Update() override final;
        void Draw() const override final;
};


#endif