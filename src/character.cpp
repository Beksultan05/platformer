#include "character.hpp"


bool Character::GetFlipX() const {return flipX;}
void Character::SetFlipX(bool flipX){this->flipX = flipX;}


void Character::SetGravity(bool useGravity){this->useGravity = useGravity;}


void Character::AddAnimation(const std::string &name, const std::vector<std::string> &frames){
    animations[name] = frames;
}


void Character::SetAnimation(const std::string &name){
    if(currentAnimation != name){
        currentAnimation = name;
        frame_index = 0;
    }
}


void Character::Update(){
    if(IsKeyPressed(KEY_F2)){
        debug = !debug;
    }

    animationTimer += GetFrameTime();

    if(animationTimer >= frameDuration){
        animationTimer -= frameDuration;
        frame_index = (frame_index+1) % animations[currentAnimation].size();
    }

    if(useGravity){
        SetVelocity({0.0f, GetVelocity().y + 0.22f});
    }
}


void Character::Draw() const {
    if(animations.find(currentAnimation) == animations.end()){
        throw std::runtime_error("Animation not found: " + currentAnimation);
    }

    const std::vector<std::string> &animation = animations.at(currentAnimation);
    const std::string &frame = animation.at(frame_index);
    TileMap::GetInstance().DrawTile(frame, GetPosition(), GetFlipX());

    if(debug){
        GameObject::Draw();
    }
}