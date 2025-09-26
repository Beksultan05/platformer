#include "level_scene.hpp"
#include "player.hpp"


Player::Player(){
    scene = std::static_pointer_cast<LevelScene>(sceneManager.GetScene("level"));

    SetLayer(100);
    SetCollider({8, 4, 56, 60});
    SetTag("player");

    AddAnimation("idle", {"40"});
    AddAnimation("run", {"40", "41", "42"});
    AddAnimation("jump", {"41"});
    SetAnimation("idle");
}


void Player::Update(){
    Character::Update();

    Vector2 velocity = GetVelocity();

    if(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)){
        velocity.x = -moveSpeed;
        SetFlipX(true);
    }

    if(IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)){
        velocity.x = moveSpeed;
        SetFlipX(false);
    }

    if((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_SPACE)) && jumpCount<jumpLimit){
        velocity.y = -jumpForce;
        jumpCount++;
    }

    if(IsKeyPressed(KEY_J) && GetTime()-lastShotTime>=reloadingTime){
        Vector2 position = GetPosition();
        std::unique_ptr<GameObject> bullet = std::make_unique<Bullet>(GetFlipX());
        bullet->SetPosition((GetFlipX() ? Vector2({position.x - 64, position.y}) : Vector2({position.x + 64, position.y})));

        PlaySound(ResourceManager::GetSound("shoot"));
        lastShotTime = GetTime();

        scene->AddGameObject(std::move(bullet));
    }

    if(velocity.x == 0) SetAnimation("idle");
    else SetAnimation("run");

    SetVelocity(velocity);
}


void Player::OnCollision(const GameObject &other){
    if(other.GetTag() == "enemy"){
        sceneManager.SetActiveScene("lose");
    }

    jumpCount = 0;
}