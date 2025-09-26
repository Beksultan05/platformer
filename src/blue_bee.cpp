#include "blue_bee.hpp"


BlueBee::BlueBee(){
    SetGravity(false);
    SetCollider({12, 8, 40, 48});
    AddAnimation("idle", {"53", "54"});
    SetAnimation("idle");
}