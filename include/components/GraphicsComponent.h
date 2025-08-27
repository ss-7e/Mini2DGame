#pragma once
#include <SFML/Graphics.hpp>
#include "../utils/Vector2.h"
#include "../graphics/SpriteSheet.h"
#include "../../include/graphics/Window.h"
#include "../components/Components.h"

class SpriteSheet;
class Entity;

class GraphicsComponent : public Component {
public:
	ComponentID getID() const override { return ComponentID::GRAPHICS; }
	~GraphicsComponent() {}
	virtual void update(Entity& entity, float elapsed) = 0;
	virtual void draw(Window* window) = 0;
	virtual void setPosition(float x, float y) = 0;
	virtual void init(const std::string& SpriteFile) = 0;
	virtual const sf::Vector2f& getSpriteScale() const = 0;
	virtual sf::Vector2i getTextureSize() const = 0;
	virtual Vector2f getBboxSize() const = 0;
};

class SpriteGraphicsComponent : public GraphicsComponent {
public:
	SpriteGraphicsComponent(float scale) : spriteScale{scale} {}
	void init(const std::string& SpriteFile) override;
	void update(Entity& entity, float elapsed) override;
	void draw(Window* window) override { window->draw(sprite); }
	void setPosition(float x, float y) override { sprite.setPosition(x, y); }
	const sf::Vector2f& getSpriteScale() const override { return sprite.getScale(); }
    sf::Vector2i getTextureSize() const override { return sf::Vector2i(static_cast<int>(texture.getSize().x), static_cast<int>(texture.getSize().y)); }
	Vector2f getBboxSize() const override;
private:
	float spriteScale;
	sf::Texture texture;
	sf::Sprite sprite;
};

class SpriteSheetGraphicsComponent : public GraphicsComponent {
public:
	SpriteSheetGraphicsComponent() {}
	void init(const std::string& spriteSheetFile) override;
	void update(Entity& entity, float elapsed) override;
	void draw(Window* window) override { window->draw(spriteSheet.getSprite()); }
	void setPosition(float x, float y) override { spriteSheet.setSpritePosition(sf::Vector2f(x, y)); }
	const sf::Vector2f& getSpriteScale() const override { return spriteSheet.getSpriteScale(); }
	sf::Vector2i getTextureSize() const override { return spriteSheet.getSpriteSize(); }
	Vector2f getBboxSize() const override;
	SpriteSheet* getSpriteSheet() { return &spriteSheet; }
private:
	SpriteSheet spriteSheet;
};

