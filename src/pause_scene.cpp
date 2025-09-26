#include "pause_scene.hpp"


PauseScene::PauseScene(const std::string &name) : Scene(name){
}


void PauseScene::Update(){
    if(IsKeyPressed(KEY_ENTER)){
        SceneManager::GetInstance().SetActiveScene("level");
    }
}


void PauseScene::Draw() const {
    ClearBackground({30, 41, 59, 255});

    {
        std::string text = "PAUSED";
        int fontSize = 70, textWidth = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), GetScreenWidth()/2 - textWidth/2, GetScreenHeight() / 4, fontSize, {251, 191, 36, 255});
    }

    {
        std::string text = "PRESS ENTER TO RESUME";
        int fontSize = 40, textWidth = MeasureText(text.c_str(), fontSize);
        DrawText(text.c_str(), GetScreenWidth()/2 - textWidth/2, GetScreenHeight()/2 - fontSize/2, fontSize, RAYWHITE);
    }
}