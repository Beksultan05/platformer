#include "cloud.hpp"


Cloud::Cloud(){
    name = (rand() & 1 ? "11" : "12");

    SetActive(true);
    SetDynamic(true);
    SetLayer(0);
    SetTag("cloud");
}


void Cloud::Update(){
    Vector2 position = GetPosition();
    position.x += GetFrameTime() * 40.0f;

    if(position.x-GetScreenWidth() >= 80.0f){
        position.x = -80.0f;
    }

    SetPosition(position);
}


void Cloud::Draw() const {
    tileMap.DrawTile(name, GetPosition());
}