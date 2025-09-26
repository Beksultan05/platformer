#include "game_object.hpp"


bool GameObject::IsActive() const {return isActive;}
void GameObject::SetActive(bool active){isActive = active;}


bool GameObject::IsDynamic() const {return isDynamic;}
void GameObject::SetDynamic(bool dynamic){this->isDynamic = dynamic;}


bool GameObject::HasCollider() const {return hasCollider;}


int GameObject::GetLayer() const {return layer;}
void GameObject::SetLayer(int layer){this->layer = layer;}


float GameObject::GetPositionX() const {return position.x;}
float GameObject::GetPositionY() const {return position.y;}
const Vector2 &GameObject::GetPosition() const {return position;}
void GameObject::SetPosition(const Vector2 &position){this->position = position;}


const Vector2 &GameObject::GetVelocity() const {return velocity;}
void GameObject::SetVelocity(const Vector2 &velocity){this->velocity = velocity;}


const Rectangle &GameObject::GetCollider() const {return collider;}
const Rectangle GameObject::GetWorldCollider() const {return {position.x + collider.x, position.y + collider.y, collider.width, collider.height};}
void GameObject::SetCollider(const Rectangle &collider){this->collider = collider, hasCollider = true;}


const std::string &GameObject::GetTag() const {return tag;}
void GameObject::SetTag(const std::string &tag){this->tag = tag;}


void GameObject::Draw() const {
    int posX = position.x + collider.x, posY = position.y + collider.y;
    for(int i=0; i<collider.width || i<collider.height; ++i){
        if(i < collider.width){
            DrawPixel(posX + i, posY, BLUE);
            DrawPixel(posX + i, posY + collider.height - 1, BLUE);
        }

        if(i < collider.height){
            DrawPixel(posX, posY + i, BLUE);
            DrawPixel(posX + collider.width - 1, posY + i, BLUE);
        }
    }

    // DrawRectangleLinesEx(collider, 1.0f, RED);
}


void GameObject::OnCollision(const GameObject &other){
}