#ifndef ENEMY_FACTORY_HPP
#define ENEMY_FACTORY_HPP


#include <memory>
#include <string>


class Enemy;


class EnemyFactory{
    public:
        static std::unique_ptr<Enemy> CreateEnemy(const std::string &s);
};


#endif