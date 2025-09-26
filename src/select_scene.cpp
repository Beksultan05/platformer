#include "select_scene.hpp"


SelectScene::SelectScene(const std::string &name) : Scene(name){
    std::ifstream file("levels.rll");
    for(std::string line; std::getline(file, line); ++count);
    file.close();

    int totalWidth = columns*rectangleWidth + (columns-1)*spacingX;
    int totalHeight = rows*rectangleHeight + (rows-1)*spacingY;
    int x = (GetScreenWidth()-totalWidth) / 2;
    Rectangle rectangle = {
        static_cast<float>(x), static_cast<float>((GetScreenHeight()-totalHeight) / 2),
        static_cast<float>(rectangleWidth), static_cast<float>(rectangleHeight)
    };
    for(int i=1; i<=rows*columns; ++i){
        rectangles.push_back(rectangle);

        if(i % columns){
            rectangle.x += rectangleWidth + spacingX;
        }
        else{
            rectangle.x = x;
            rectangle.y += rectangleHeight + spacingY;
        }
    }
}


void SelectScene::Update(){
    hovered = -1;
    for(std::size_t i=0; i<rectangles.size(); ++i){
        if(CheckCollisionPointRec(GetMousePosition(), rectangles[i])){
            hovered = i;

            break;
        }
    }

    t = (hovered == -1 ? 0 : std::fmin(t + GetFrameTime()*4.0f, 1.0f));

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && hovered!=-1 && hovered<count){
        SceneManager &sceneManager = SceneManager::GetInstance();
        std::shared_ptr<LevelScene> scene = std::static_pointer_cast<LevelScene>(sceneManager.GetScene("level"));
        scene->gameObjects.clear();
        scene->LoadLevel(static_cast<std::size_t>(hovered));
        sceneManager.SetActiveScene("level");
    }
}


void SelectScene::Draw() const {
    ClearBackground(GRAY);

    for(std::size_t i=0; i<rectangles.size(); ++i){
        int fontSize = 60;
        float scale = Lerp(1.0f, 1.16f, std::sqrt(t));
        Color color = (i == hovered ? YELLOW : WHITE);
        Rectangle rectangle = rectangles.at(i);
        std::string text = (i < count ? std::to_string(i + 1) : "NONE");

        if(i == hovered){
            float newWidth = rectangle.width * scale;
            float widthDifference = newWidth - rectangle.width;
            rectangle.x -= widthDifference / 2;
            rectangle.width += widthDifference;

            float newHeight = rectangle.height * scale;
            float heightDifference = newHeight - rectangle.height;
            rectangle.y -= heightDifference / 2;
            rectangle.height += heightDifference;

            fontSize = std::ceil(fontSize * scale);
            // fontSize = std::floor(fontSize * scale);
            // fontSize = std::round(fontSize * scale);
            // fontSize = std::trunc(fontSize * scale);
        }

        DrawRectangleRoundedLines(rectangle, 0.1f, 2, color);

        int textWidth = MeasureText(text.c_str(), fontSize);
        int posX = rectangle.x + (rectangle.width-textWidth)/2;
        int posY = rectangle.y + (rectangle.height-fontSize)/2;
        DrawText(text.c_str(), posX, posY, fontSize, color);
    }
}