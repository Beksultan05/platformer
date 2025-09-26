#include "lose_scene.hpp"


LoseScene::LoseScene(const std::string &name) : Scene(name){
}


void LoseScene::Update(){
    if(IsKeyPressed(KEY_ENTER)){
        SceneManager::GetInstance().SetActiveScene("main");
    }
}


void LoseScene::Draw() const {
    ClearBackground({59, 7, 100, 255});

    const char* title = "YOU DIED";
    int titleSize = 80;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, GetScreenWidth()/2 - titleWidth/2, GetScreenHeight()/3, titleSize, Color{190, 18, 60, 255});

    const char* retry = "ENTER - Back to main menu";
    int retrySize = 40;
    int retryWidth = MeasureText(retry, retrySize);
    DrawText(retry, GetScreenWidth()/2 - retryWidth/2, GetScreenHeight()/2, retrySize, RAYWHITE);

    const char* menu = "ESC - Close game";
    int menuSize = 30;
    int menuWidth = MeasureText(menu, menuSize);
    DrawText(menu, GetScreenWidth()/2 - menuWidth/2, GetScreenHeight()/2 + 60, menuSize, Color{245, 245, 244, 255});
}