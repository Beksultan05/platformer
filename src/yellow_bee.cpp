#include "yellow_bee.hpp"


YellowBee::YellowBee(){
    // SetActive(true);
    // SetDynamic(false);
    // SetLayer(5);

    SetGravity(false);
    SetCollider({12, 12, 40, 44});
    AddAnimation("idle", {"51", "52"});
    SetAnimation("idle");
}