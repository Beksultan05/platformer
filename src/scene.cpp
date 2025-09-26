#include "scene.hpp"


Scene::Scene(const std::string &name) : name(name){
}


const std::string &Scene::GetName() const {return name;}
void Scene::SetName(const std::string &name){this->name = name;}


SceneManager &SceneManager::GetInstance(){
    static SceneManager instance;

    return instance;
}


const std::shared_ptr<Scene> &SceneManager::GetScene(const std::string &sceneName) const {
    for(auto &scene : scenes){
        if(scene->GetName() == sceneName){
            return scene;
        }
    }
}


void SceneManager::AddScene(const std::shared_ptr<Scene> &scene){
    scenes.push_back(scene);
}


void SceneManager::RemoveScene(const std::string &sceneName){
    for(std::size_t i=0; i<scenes.size(); ++i){
        if(scenes[i]->GetName() == sceneName){
            scenes.erase(scenes.begin() + i);

            return;
        }
    }
}


void SceneManager::SetActiveScene(const std::string &sceneName){
    for(auto &scene : scenes){
        if(scene->GetName() == sceneName){
            activeScene = scene;

            return;
        }
    }
}


void SceneManager::ShowActiveScene() const {
    if(activeScene != nullptr) activeScene->Update();

    BeginDrawing();
    ClearBackground(BLACK);
    if(activeScene != nullptr) activeScene->Draw();
    EndDrawing();
}