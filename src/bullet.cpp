#include "bullet.hpp"


bool Bullet::debug = false;


Bullet::Bullet(bool flipX) : flipX(flipX){
    SetActive(true);
    SetDynamic(true);
    SetLayer(1);
    SetCollider({8.0f, 20.0f, 48.0f, 24.0f});
    SetTag("bullet");
}


void Bullet::Update(){
    if(IsKeyPressed(KEY_F3)){
        debug = !debug;
    }

    SetVelocity({(flipX ? -speedX : speedX), 0.0f});
}


void Bullet::Draw() const {
    tileMap.DrawTile("44", GetPosition(), flipX);

    if(debug){
        GameObject::Draw();
    }
}


void Bullet::OnCollision(const GameObject &other){
    SetActive(false);
}