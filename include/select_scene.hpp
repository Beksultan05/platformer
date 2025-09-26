#ifndef SELECT_SCENE_HPP
#define SELECT_SCENE_HPP


#include <cmath>
#include <cstddef>
#include <fstream>
#include <string>
#include <memory>
#include <vector>
#include "raylib.h"
#include "raymath.h"
#include "level_scene.hpp"
#include "scene.hpp"


class SelectScene : public Scene{
    private:
        int hovered = -1;
        int rows = 2, columns = 3;
        int spacingX = 180, spacingY = 80;
        int rectangleWidth = 250, rectangleHeight = 250;
        float t = 0;
        std::size_t count = 0;
        std::vector<Rectangle> rectangles;

    public:
        SelectScene(const std::string &name);

        void Update() override;
        void Draw() const override;
};


#endif