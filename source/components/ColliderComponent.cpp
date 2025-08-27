#include "../../include/components/ColliderComponent.h"
#include "../../include/entities/Entity.h"
#include"../../include/utils/Rectangle.h"
#include<iostream>

ColliderComponent::ColliderComponent(Vector2f size, Vector2f pos) : bboxSize(size)
{
    boundingBox.setTopLeft(pos);
    boundingBox.setBottomRight({ pos.x + size.x, pos.y + size.y });
}

bool ColliderComponent::interesects(Rectangle other)
{
    return boundingBox.intersects(other);
}

void ColliderComponent::draw(Window* window)
{
    window->draw(boundingBox.getDrawableRect());
}