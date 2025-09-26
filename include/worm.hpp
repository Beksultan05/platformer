#ifndef WORM_HPP
#define WORM_HPP


#include "enemy.hpp"


class Worm final : public Enemy{
    private:
        float direction = 1.0f;

    public:
        Worm();

        // void Update() override final;
        // void OnCollision(const GameObject &other) override final;
};


#endif