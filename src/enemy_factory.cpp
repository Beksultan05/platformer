#include "blue_bee.hpp"
#include "enemy.hpp"
#include "enemy_factory.hpp"
#include "worm.hpp"
#include "yellow_bee.hpp"


std::unique_ptr<Enemy> EnemyFactory::CreateEnemy(const std::string &s){
    if(s == "blue bee"){
        return std::make_unique<BlueBee>();
    }
    else if(s == "worm"){
        return std::make_unique<Worm>();
    }
    else if(s == "yellow bee"){
        return std::make_unique<YellowBee>();
    }

    return nullptr;
}