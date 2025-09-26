#include "tile_map.hpp"


TileMap::TileMap(){
    const int rows = 6, columns = 10, tileSize = 64;
    for(int i=0; i<rows; ++i){
        for(int j=0; j<columns; ++j){
            ResourceManager::ImageCopy("copy", ResourceManager::GetImage("tilemap"));
            ResourceManager::ImageCrop("copy", {
                static_cast<float>(j * tileSize), static_cast<float>(i * tileSize),
                static_cast<float>(tileSize), static_cast<float>(tileSize)
            });
            ResourceManager::LoadTextureFromImage(std::to_string(i*columns + j), ResourceManager::GetImage("copy"));
            ResourceManager::UnloadImage("copy");
        }
    }
}


TileMap &TileMap::GetInstance(){
    static TileMap instance;

    return instance;
}


void TileMap::DrawTile(const std::string &name, const Vector2 &position){
    DrawTextureV(ResourceManager::GetTexture(name), position, WHITE);
}


void TileMap::DrawTile(const std::string &name, const Vector2 &position, bool flipX){
    const Texture2D &texture = ResourceManager::GetTexture(name);
    Rectangle source = {
        static_cast<float>(0), static_cast<float>(0),
        static_cast<float>(texture.width), static_cast<float>(texture.height)
    };
    if(flipX) source.width *= -1;

    DrawTextureRec(texture, source, position, WHITE);
}