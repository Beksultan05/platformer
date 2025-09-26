#ifndef SCENE_HPP
#define SCENE_HPP


#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "raylib.h"


class Scene{
    private:
        std::string name;

    public:
        Scene(const std::string &name);
        virtual ~Scene() = default;

        const std::string &GetName() const;
        void SetName(const std::string &name);

        virtual void Update() = 0;
        virtual void Draw() const = 0;
};


class SceneManager{
    private:
        std::shared_ptr<Scene> activeScene;
        std::vector<std::shared_ptr<Scene>> scenes;

        SceneManager() = default;
        ~SceneManager() = default;

    public:
        SceneManager(const SceneManager &) = delete;
        SceneManager &operator =(const SceneManager &) = delete;

        static SceneManager &GetInstance();

        const std::shared_ptr<Scene> &GetScene(const std::string &sceneName) const;
        void AddScene(const std::shared_ptr<Scene> &scene);
        void RemoveScene(const std::string &sceneName);
        void SetActiveScene(const std::string &sceneName);
        void ShowActiveScene() const;
};


#endif