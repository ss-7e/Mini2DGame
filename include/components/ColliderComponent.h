#pragma once
#include "../utils/Rectangle.h"
#include "../utils/Vector2.h"
#include "../components/Components.h"

class Entity;
class Window;
class ColliderComponent : public Component {
public:
	ComponentID getID() const override { return ComponentID::COLLIDER; }
	ColliderComponent(Vector2f size, Vector2f pos);
	~ColliderComponent() {}
	
	const Rectangle& getBoundingBox() const { return boundingBox; }
	const Vector2f& getSize() const { return bboxSize; }
	void setBoundingBox(const Rectangle& box) { boundingBox = box; }
	bool interesects(Rectangle other);

	void draw(Window* window);
private:
	Vector2f bboxSize;
	Rectangle boundingBox;
};