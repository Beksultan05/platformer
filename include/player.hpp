#ifndef PLAYER_HPP
#define PLAYER_HPP


#include "raylib.h"
#include "raymath.h"
#include "character.hpp"
#include "bullet.hpp"
#include "scene.hpp"


class LevelScene;


class Player final : public Character{
    private:
        int jumpCount = 0, jumpLimit = 2;
        float jumpForce = 6.0f, moveSpeed = 2.0f;
        double lastShotTime = 0.0, reloadingTime = 2.0;
        std::shared_ptr<LevelScene> scene;

    public:
        Player();

        void Update() override final;
        void OnCollision(const GameObject &other) override final;
};


#endif