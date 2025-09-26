#include "worm.hpp"


Worm::Worm(){
    SetCollider({12, 36, 44, 28});
    AddAnimation("idle", {"55", "56"});
    SetAnimation("idle");
}


// void Worm::Update(){
//     Enemy::Update();

//     // Vector2 velocity = GetVelocity();
//     // velocity.x = direction;

//     // SetVelocity(velocity);
// }


// void Worm::OnCollision(const GameObject &other){
//     Enemy::OnCollision(other);

//     // direction *= -1.0f;
// }