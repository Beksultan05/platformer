#ifndef GAME_OBJECT_HPP
#define GAME_OBJECT_HPP


#include <memory>
#include <string>
#include "raylib.h"
#include "scene.hpp"
#include "tile_map.hpp"


class LevelScene;


class GameObject{
    private:
        bool isActive = true, isDynamic = true, hasCollider = false;
        int layer = 0;
        Vector2 position = {0.0f, 0.0f}, velocity = {0.0f, 0.0f};
        Rectangle collider = {0.0f, 0.0f, 0.0f, 0.0f};
        std::string tag = "default";

    public:
        SceneManager &sceneManager = SceneManager::GetInstance();
        TileMap &tileMap = TileMap::GetInstance();

        GameObject() = default;
        virtual ~GameObject() = default;

        bool IsActive() const;
        void SetActive(bool active);

        bool IsDynamic() const;
        void SetDynamic(bool dynamic);

        bool HasCollider() const;

        int GetLayer() const;
        void SetLayer(int layer);

        float GetPositionX() const;
        float GetPositionY() const;
        const Vector2 &GetPosition() const;
        void SetPosition(const Vector2 &position);

        const Vector2 &GetVelocity() const;
        void SetVelocity(const Vector2 &velocity);

        const Rectangle &GetCollider() const;
        const Rectangle GetWorldCollider() const;
        void SetCollider(const Rectangle &collider);

        const std::string &GetTag() const;
        void SetTag(const std::string &tag);

        virtual void Update() = 0;
        virtual void Draw() const = 0;
        virtual void OnCollision(const GameObject &other);
};


#endif