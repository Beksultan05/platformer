#include "level_scene.hpp"
#include "enemy.hpp"


Enemy::Enemy() : scene(std::static_pointer_cast<LevelScene>(sceneManager.GetScene("level"))), gameObjects(scene->gameObjects){
    AddAnimation("defeated", {"defeated_0", "defeated_1", "defeated_2", "defeated_3", "defeated_4", "defeated_5"});

    SetTag("enemy");
}


void Enemy::Update(){
    Character::Update();

    for(std::size_t i=0; i<gameObjects.size(); ++i){
        if(gameObjects[i]->GetTag() != "player") continue;

        SetFlipX(gameObjects[i]->GetPositionX() <= GetPositionX());
    }
}


void Enemy::OnCollision(const GameObject &other){
    if(other.GetTag() == "bullet"){
        // SetAnimation("defeated");
        SetActive(false);
    }
}