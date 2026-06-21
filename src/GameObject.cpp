#include "GameObject.h"

GameObject::GameObject()
    : m_x(0.0f)
    , m_y(0.0f)
{
}

void GameObject::draw(sf::RenderWindow& window) const {
    window.draw(m_sprite);
}

void GameObject::setTexture(const sf::Texture& texture) {
    m_sprite.setTexture(texture);
    // Center the origin
    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
}

void GameObject::setPosition(float x, float y) {
    m_x = x;
    m_y = y;
    syncSpritePosition();
}

sf::Vector2f GameObject::getPosition() const {
    return {m_x, m_y};
}

sf::FloatRect GameObject::getHitbox() const {
    sf::FloatRect bounds = m_sprite.getGlobalBounds();
    float shrinkX = bounds.width * HITBOX_SHRINK;
    float shrinkY = bounds.height * HITBOX_SHRINK;
    return sf::FloatRect(
        bounds.left + shrinkX,
        bounds.top + shrinkY,
        bounds.width - 2.0f * shrinkX,
        bounds.height - 2.0f * shrinkY
    );
}

sf::FloatRect GameObject::getBounds() const {
    return m_sprite.getGlobalBounds();
}

void GameObject::syncSpritePosition() {
    m_sprite.setPosition(m_x, m_y);
}

void GameObject::setScale(float scaleX, float scaleY) {
    m_sprite.setScale(scaleX, scaleY);
    // Re-center origin after scale change
    sf::FloatRect bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
}
