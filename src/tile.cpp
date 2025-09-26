#include "tile.hpp"


Tile::Tile(const std::string &textureName) : textureName(textureName){
    SetDynamic(false);
    SetLayer(1);
    SetTag("tile");

    if(textureName=="13" || textureName=="16"){
        SetCollider({0.0f, 0.0f, 16.0f, 64.0f});
    }
    else if(textureName=="15" || textureName=="18"){
        SetCollider({48.0f, 0.0f, 16.0f, 64.0f});
    }

    for(auto item : {4, 7, 20, 21, 22}){
        if(std::to_string(item) == textureName){
            SetCollider({0.0f, 0.0f, 64.0f, 16.0f});
        }
    }

    for(auto item : {3, 5, 6, 8, 9, 19, 27, 28, 29}){
        if(std::to_string(item) == textureName){
            SetCollider({0.0f, 0.0f, 64.0f, 64.0f});
        }
    }
}


void Tile::Update(){
    if(IsKeyPressed(KEY_F1)){
        debug = !debug;
    }
}


void Tile::Draw() const {
    tileMap.DrawTile(textureName, GetPosition());

    if(debug){
        GameObject::Draw();
    }
}