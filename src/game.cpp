#include "game.hpp"
#include "scenes.hpp"
#include "resource_manager.hpp"


Game::Game(int width, int height, const std::string &title){
    InitWindow(width, height, title.c_str());
    InitAudioDevice();
    SetTargetFPS(60);

    {
        ResourceManager::LoadImageFromFile("tilemap", "data/tilemap_packed.png");
        ResourceManager::ImageResizeNN("tilemap", 160 * 4, 96 * 4);
    }

    {
        ResourceManager::LoadImageFromFile("defeated", "data/defeated.png");
        ResourceManager::ImageResizeNN("defeated", 384, 64);

        std::vector<std::string> textureNames;
        for(int i=0; i<6; ++i){
            ResourceManager::ImageCopy("copy", ResourceManager::GetImage("defeated"));
            ResourceManager::ImageCrop("copy", {static_cast<float>(i * 64), 0.0f, 64.0f, 64.0f});
            ResourceManager::LoadTextureFromImage("defeated_" + std::to_string(i), ResourceManager::GetImage("copy"));
            ResourceManager::UnloadImage("copy");
        }
    }

    ResourceManager::LoadMusicFromFile("music", "data/music.mp3");
    ResourceManager::LoadSoundFromFile("shoot", "data/shoot.wav");

    {
        std::shared_ptr<Scene> ptr = std::make_unique<MainScene>("main");
        sceneManager.AddScene(ptr);
    }

    {
        std::shared_ptr<Scene> ptr = std::make_shared<SelectScene>("select");
        sceneManager.AddScene(ptr);
    }

    {
        std::shared_ptr<Scene> ptr = std::make_shared<LevelScene>("level");
        sceneManager.AddScene(ptr);
    }

    {
        std::shared_ptr<Scene> ptr = std::make_shared<PauseScene>("pause");
        sceneManager.AddScene(ptr);
    }

    {
        std::shared_ptr<Scene> ptr = std::make_shared<LoseScene>("lose");
        sceneManager.AddScene(ptr);
    }

    {
        std::shared_ptr<Scene> ptr = std::make_shared<WinScene>("win");
        sceneManager.AddScene(ptr);
    }

    sceneManager.SetActiveScene("main");
}


Game::~Game(){
    ResourceManager::Clear();

    CloseAudioDevice();
    CloseWindow();
}


void Game::Run(){
    PlayMusicStream(ResourceManager::GetMusic("music"));

    while(!WindowShouldClose()){
        UpdateMusicStream(ResourceManager::GetMusic("music"));

        sceneManager.ShowActiveScene();
    }
}