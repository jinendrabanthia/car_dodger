#include "Car.h"

Car::Car()
    : m_velocity(0.0f, 0.0f)
{
}

sf::Vector2f Car::getVelocity() const {
    return m_velocity;
}

sf::Vector2f Car::getLeftTirePos() const {
    sf::FloatRect bounds = getBounds();
    return {bounds.left + bounds.width * 0.2f, bounds.top + bounds.height * 0.85f};
}

sf::Vector2f Car::getRightTirePos() const {
    sf::FloatRect bounds = getBounds();
    return {bounds.left + bounds.width * 0.8f, bounds.top + bounds.height * 0.85f};
}

sf::Vector2f Car::getExhaustPos() const {
    sf::FloatRect bounds = getBounds();
    return {bounds.left + bounds.width * 0.5f, bounds.top + bounds.height};
}
