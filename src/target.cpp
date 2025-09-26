#include "target.hpp"


Target::Target(){
    SetActive(true);
    SetDynamic(false);
    SetLayer(1);
    SetCollider({4.0f, 8.0f, 52.0f, 56.0f});
}


void Target::Update(){
    if(IsKeyPressed(KEY_F4)){
        debug = !debug;
    }
}


void Target::Draw() const {
    tileMap.DrawTile("45", GetPosition());

    if(debug){
        GameObject::Draw();
    }
}


void Target::OnCollision(const GameObject &other){
    if(other.GetTag() == "player"){
        sceneManager.SetActiveScene("win");
    }
}