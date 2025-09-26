#include "main_scene.hpp"


MainScene::MainScene(const std::string &name) : Scene(name){
}


void MainScene::Update(){
    if(IsKeyPressed(KEY_ENTER)){
        SceneManager::GetInstance().SetActiveScene("select");
    }
}


void MainScene::Draw() const {
    ClearBackground({252, 223, 205, 255});

    {
        std::string text = "PLATFORMER";
        int fontSize = 80, width = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), GetScreenWidth()/2 - width/2, GetScreenHeight() / 3, fontSize, {234, 88, 12, 255});
    }

    {
        std::string text = "PRESS ENTER TO START";
        int fontSize = 24, width = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), GetScreenWidth()/2 - width/2, GetScreenHeight() / 2, fontSize, {71, 85, 105, 255});
    }
}