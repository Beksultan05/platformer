#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP


#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include "raylib.h"


class ResourceManager{
    private:
        static std::vector<std::string> imageNames;
        static std::unordered_map<std::string, Image> images;

        static std::vector<std::string> musicNames;
        static std::unordered_map<std::string, Music> musics;

        static std::vector<std::string> soundNames;
        static std::unordered_map<std::string, Sound> sounds;

        static std::vector<std::string> textureNames;
        static std::unordered_map<std::string, Texture2D> textures;

    public:
        static void Clear();

        static void LoadImageFromFile(const std::string &imageName, const std::string &fileName);
        static void ImageCopy(const std::string &imageName, const Image &image);
        static void ImageCrop(const std::string &imageName, const Rectangle &crop);
        static void ImageResizeNN(const std::string &imageName, int newWidth, int newHeight);
        static Image &GetImage(const std::string &imageName);
        static void UnloadImage(const std::string &imageName);

        static void LoadMusicFromFile(const std::string &musicName, const std::string &fileName);
        static Music &GetMusic(const std::string &musicName);
        static void UnloadMusic(const std::string &musicName);

        static void LoadSoundFromFile(const std::string &soundName, const std::string &fileName);
        static Sound &GetSound(const std::string &soundName);
        static void UnloadSound(const std::string &soundName);

        static void LoadTextureFromImage(const std::string &textureName, const Image &image);
        static const Texture2D &GetTexture(const std::string &textureName);
        static void UnloadTexture(const std::string &textureName);
};


#endif