#include "blue_bee.hpp"
#include "cloud.hpp"
#include "enemy_factory.hpp"
#include "game_object.hpp"
#include "level_scene.hpp"
#include "player.hpp"
#include "target.hpp"
#include "tile.hpp"
#include "worm.hpp"
#include "yellow_bee.hpp"


LevelScene::LevelScene(const std::string &name) : Scene(name){
    std::ifstream file("levels.rll");
    for(std::string line; std::getline(file, line); lines.push_back(line));
    file.close();
}


void LevelScene::AddGameObject(std::unique_ptr<GameObject> gameObject){
    auto iterator = std::upper_bound(gameObjects.begin(), gameObjects.end(), gameObject, [](const auto &a, const auto &b){
        return a->GetLayer() < b->GetLayer();
    });

    gameObjects.insert(iterator, std::move(gameObject));
}


void LevelScene::LoadLevel(std::size_t index){
    std::size_t k = 0;
    std::string &line = lines.at(index);
    for(int i=0; i<12; ++i){
        for(int j=0; j<20; ++j){
            if(line.at(k) == '|') k++;

            if(line.at(k) != '?'){
                std::string textureName = (line.at(k) == '0' ? line.substr(k + 1, 1) : line.substr(k, 2));
                std::unique_ptr<GameObject> tile = std::make_unique<Tile>(textureName);
                tile->SetPosition({j * 64, i * 64});

                AddGameObject(std::move(tile));
            }

            k += 2;
        }
    }
    for(int i=0; i<12; ++i){
        for(int j=0; j<20; ++j){
            if(line.at(k) == '|') k++;

            switch(line.at(k)){
                case 'B':{
                    // std::unique_ptr<GameObject> bee = EnemyFactory::CreateEnemy("blue bee");
                    std::unique_ptr<GameObject> bee = std::make_unique<BlueBee>();
                    bee->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(bee));

                    break;
                }

                case 'C':{
                    std::unique_ptr<GameObject> cloud = std::make_unique<Cloud>();
                    cloud->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(cloud));

                    break;
                }

                case 'P':{
                    std::unique_ptr<GameObject> player = std::make_unique<Player>();
                    player->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(player));

                    break;
                }

                case 'T':{
                    std::unique_ptr<GameObject> target = std::make_unique<Target>();
                    target->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(target));

                    break;
                }

                case 'W':{
                    // auto enemy = EnemyFactory::CreateEnemy("blue bee");
                    // std::unique_ptr<GameObject> worm(std::move(enemy));
                    // std::unique_ptr<GameObject> worm = EnemyFactory::CreateEnemy("worm");
                    // std::unique_ptr<GameObject> worm = std::unique_ptr<GameObject>(EnemyFactory::CreateEnemy("blue bee").release());
                    std::unique_ptr<GameObject> worm = std::make_unique<Worm>();
                    worm->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(worm));

                    break;
                }

                case 'Y':{
                    std::unique_ptr<GameObject> bee = std::make_unique<YellowBee>();
                    bee->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    AddGameObject(std::move(bee));

                    // std::unique_ptr<GameObject> worm = EnemyFactory::CreateEnemy("yellow bee");
                    // worm->SetPosition({static_cast<float>(j * 64), static_cast<float>(i * 64)});

                    // AddGameObject(std::move(worm));

                    break;
                }
            }

            k += 1;
        }
    }
}


void LevelScene::Update(){
    if(IsKeyPressed(KEY_P)){
        SceneManager::GetInstance().SetActiveScene("pause");
    }

    for(const auto &gameObject : gameObjects){
        if(gameObject->IsActive()){
            gameObject->Update();
        }
    }

    std::vector<std::set<std::size_t>> collisions(gameObjects.size(), std::set<std::size_t>());
    for(std::size_t i=0; i<gameObjects.size(); ++i){
        if(!gameObjects[i]->IsActive()) continue;
        if(!gameObjects[i]->HasCollider()) continue;

        Vector2 velocity = gameObjects[i]->GetVelocity();

        bool collisionY = false;
        Rectangle collider1 = gameObjects[i]->GetWorldCollider();
        collider1.y += velocity.y;
        for(std::size_t j=0; j<gameObjects.size(); ++j){
            if(j == i) continue;
            if(!gameObjects[j]->IsActive()) continue;
            if(!gameObjects[j]->HasCollider()) continue;

            if(CheckCollisionRecs(collider1, gameObjects[j]->GetWorldCollider())){
                collisionY = true;
                collisions[i].insert(j);
                collisions[j].insert(i);
            }
        }

        if(collisionY){
            velocity.y = 0.0f;
        }

        bool collisionX = false;
        Rectangle collider2 = gameObjects[i]->GetWorldCollider();
        collider2.x += velocity.x;
        for(std::size_t j=0; j<gameObjects.size(); ++j){
            if(j == i) continue;
            if(!gameObjects[j]->IsActive()) continue;
            if(!gameObjects[j]->HasCollider()) continue;

            if(CheckCollisionRecs(collider2, gameObjects[j]->GetWorldCollider())){
                collisionX = true;
                collisions[i].insert(j);
                collisions[j].insert(i);
            }
        }

        if(collisionX){
            velocity.x = 0.0f;
        }

        gameObjects[i]->SetPosition(Vector2Add(gameObjects[i]->GetPosition(), velocity));
        gameObjects[i]->SetVelocity(velocity);
    }

    for(std::size_t i=0; i<gameObjects.size(); ++i){
        for(const auto &item : collisions[i]){
            gameObjects[i]->OnCollision(*gameObjects[item]);
        }
    }

    // gameObjects.erase(
    //     std::remove_if(
    //         gameObjects.begin(),
    //         gameObjects.end(),
    //         [](const GameObject &item){
    //             return item.IsActive();
    //         }
    //     ),
    //     gameObjects.end()
    // );
}


void LevelScene::Draw() const {
    ClearBackground({252, 223, 205, 255});

    for(const auto &gameObject : gameObjects){
        if(gameObject->IsActive()){
            gameObject->Draw();
        }
    }
}