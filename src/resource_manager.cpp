#include "resource_manager.hpp"


std::vector<std::string> ResourceManager::imageNames;
std::unordered_map<std::string, Image> ResourceManager::images;


std::vector<std::string> ResourceManager::musicNames;
std::unordered_map<std::string, Music> ResourceManager::musics;


std::vector<std::string> ResourceManager::soundNames;
std::unordered_map<std::string, Sound> ResourceManager::sounds;


std::vector<std::string> ResourceManager::textureNames;
std::unordered_map<std::string, Texture2D> ResourceManager::textures;


void ResourceManager::Clear(){
    for(auto &imageName : imageNames){
        UnloadImage(imageName);
    }

    for(auto &musicName : musicNames){
        UnloadMusic(musicName);
    }

    for(auto &soundName : soundNames){
        UnloadSound(soundName);
    
    }

    for(auto &textureName : textureNames){
        UnloadTexture(textureName);
    }

    imageNames.clear();
    musicNames.clear();
    soundNames.clear();
    textureNames.clear();
}


void ResourceManager::LoadImageFromFile(const std::string &imageName, const std::string &fileName){
    imageNames.push_back(imageName);
    images.insert({imageName, LoadImage(fileName.c_str())});
}


void ResourceManager::ImageCopy(const std::string &imageName, const Image &image){
    imageNames.push_back(imageName);
    images.insert({imageName, ::ImageCopy(image)});
}


void ResourceManager::ImageCrop(const std::string &imageName, const Rectangle &crop){
    ::ImageCrop(&GetImage(imageName), crop);
}


void ResourceManager::ImageResizeNN(const std::string &imageName, int newWidth, int newHeight){
    ::ImageResizeNN(&GetImage(imageName), newWidth, newHeight);
}


Image &ResourceManager::GetImage(const std::string &imageName){
    auto iterator = images.find(imageName);
    if(iterator == images.end()){
        throw std::runtime_error("Image not found: " + imageName);
    }

    return iterator->second;
}


void ResourceManager::UnloadImage(const std::string &imageName){
    auto iterator = images.find(imageName);
    if(iterator != images.end()){
        ::UnloadImage(iterator->second);

        images.erase(iterator);
    }
}


void ResourceManager::LoadMusicFromFile(const std::string &musicName, const std::string &fileName){
    musicNames.push_back(musicName);
    musics[musicName] = LoadMusicStream(fileName.c_str());
}


Music &ResourceManager::GetMusic(const std::string &musicName){
    auto iterator = musics.find(musicName);
    if(iterator == musics.end()){
        throw std::runtime_error("Image not found: " + musicName);
    }

    return iterator->second;
}


void ResourceManager::UnloadMusic(const std::string &name){
    auto iterator = musics.find(name);
    if(iterator != musics.end()){
        UnloadMusicStream(iterator->second);

        musics.erase(iterator);
    }
}


void ResourceManager::LoadSoundFromFile(const std::string &name, const std::string &fileName){
    soundNames.push_back(name);
    sounds[name] = LoadSound(fileName.c_str());
}


Sound &ResourceManager::GetSound(const std::string &soundName){
    auto iterator = sounds.find(soundName);
    if(iterator == sounds.end()){
        throw std::runtime_error("Sound not found: " + soundName);
    }

    return iterator->second;
}


void ResourceManager::UnloadSound(const std::string &name){
    auto iterator = sounds.find(name);
    if(iterator != sounds.end()){
        ::UnloadSound(iterator->second);

        sounds.erase(iterator);
    }
}


void ResourceManager::LoadTextureFromImage(const std::string &textureName, const Image &image){
    textureNames.push_back(textureName);
    textures[textureName] = ::LoadTextureFromImage(image);
}


const Texture2D &ResourceManager::GetTexture(const std::string &textureName){
    auto iterator = textures.find(textureName);
    if(iterator == textures.end()){
        throw std::runtime_error("Texture not found: " + textureName);
    }

    return iterator->second;
}


void ResourceManager::UnloadTexture(const std::string &textureName){
    auto iterator = textures.find(textureName);
    if(iterator != textures.end()){
        ::UnloadTexture(iterator->second);

        textures.erase(iterator);
    }
}