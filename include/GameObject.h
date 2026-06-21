#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"

class GameObject {
public:
    GameObject();
    virtual ~GameObject() = default;

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) const;

    void setTexture(const sf::Texture& texture);
    void setPosition(float x, float y);
    sf::Vector2f getPosition() const;
    sf::FloatRect getHitbox() const;
    sf::FloatRect getBounds() const;
    void setScale(float scaleX, float scaleY);

protected:
    sf::Sprite m_sprite;
    float m_x;
    float m_y;

    void syncSpritePosition();
};
