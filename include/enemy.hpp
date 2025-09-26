#ifndef ENEMY_HPP
#define ENEMY_HPP


#include <cstddef>
#include <memory>
#include <vector>
#include "character.hpp"
#include "game_object.hpp"
#include "scene.hpp"


class LevelScene;


class Enemy : public Character{
    private:
        std::shared_ptr<LevelScene> scene;
        std::vector<std::unique_ptr<GameObject>> &gameObjects;

    public:
        Enemy();

        void Update() override;
        void OnCollision(const GameObject &other) override;
};


#endif