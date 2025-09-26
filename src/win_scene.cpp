#include "win_scene.hpp"


WinScene::WinScene(const std::string &name) : Scene(name){
}


void WinScene::Update(){
    if(IsKeyPressed(KEY_ENTER)){
        SceneManager::GetInstance().SetActiveScene("select");
    }
}


void WinScene::Draw() const {
    ClearBackground({255, 238, 186, 255});

    const char* title = "VICTORY!";
    int titleSize = 80;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, GetScreenWidth()/2 - titleWidth/2, GetScreenHeight()/3, titleSize, {195, 118, 61, 255});

    const char* cont = "ENTER - Select next Level";
    int contSize = 40;
    int contWidth = MeasureText(cont, contSize);
    DrawText(cont, GetScreenWidth()/2 - contWidth/2, GetScreenHeight()/2, contSize, BROWN);
}